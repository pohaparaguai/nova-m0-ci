#include "nova/physics/physics_world.h"

#include <Jolt/Jolt.h>
#include <Jolt/RegisterTypes.h>
#include <Jolt/Core/Factory.h>
#include <Jolt/Core/TempAllocator.h>
#include <Jolt/Core/JobSystemThreadPool.h>
#include <Jolt/Physics/PhysicsSettings.h>
#include <Jolt/Physics/PhysicsSystem.h>
#include <Jolt/Physics/Collision/Shape/BoxShape.h>
#include <Jolt/Physics/Collision/Shape/SphereShape.h>
#include <Jolt/Physics/Body/BodyCreationSettings.h>

#include "layers.h"

#include <algorithm>
#include <cstdarg>
#include <cstdio>
#include <mutex>
#include <vector>

using namespace JPH;
using namespace JPH::literals;

namespace nova {
namespace {

void TraceImpl(const char *fmt, ...) {
    va_list a; va_start(a, fmt); vfprintf(stderr, fmt, a); va_end(a);
    fprintf(stderr, "\n");
}

// Runtime do Jolt: registra uma vez por processo (alocador/factory/tipos).
// Engine real teria init/shutdown explícito; aqui vive pelo processo (TODO M0+).
void ensure_jolt_runtime() {
    static std::once_flag once;
    std::call_once(once, [] {
        RegisterDefaultAllocator();
        Trace = TraceImpl;
        Factory::sInstance = new Factory();
        RegisterTypes();
    });
}

struct Hasher {                                    // FNV-1a 64 (mesmo do T2)
    uint64_t h = 1469598103934665603ull;
    void bytes(const void *p, size_t n) {
        const uint8_t *b = static_cast<const uint8_t *>(p);
        for (size_t i = 0; i < n; ++i) { h ^= b[i]; h *= 1099511628211ull; }
    }
    void f(float v) { bytes(&v, sizeof v); }
};

} // namespace

struct PhysicsWorld::Impl {
    detail::BPLayerInterfaceImpl              bpli;
    detail::ObjectVsBroadPhaseLayerFilterImpl ovbpf;
    detail::ObjectLayerPairFilterImpl         olpf;
    PhysicsSystem                             ps;
    TempAllocatorImpl                         temp{64 * 1024 * 1024};
    JobSystemThreadPool                       jobs;
    std::vector<BodyID>                       bodies;     // índice nova::BodyId -> JPH::BodyID

    explicit Impl(int threads)
        : jobs(cMaxPhysicsJobs, cMaxPhysicsBarriers, threads) {
        ps.Init(10240, 0, 65536, 20480, bpli, ovbpf, olpf);
        ps.SetGravity(Vec3(0.0f, -9.81f, 0.0f));
    }
};

PhysicsWorld::PhysicsWorld(int threads) {
    ensure_jolt_runtime();
    p_ = std::make_unique<Impl>(threads);
}
PhysicsWorld::~PhysicsWorld() = default;
PhysicsWorld::PhysicsWorld(PhysicsWorld &&) noexcept = default;
PhysicsWorld &PhysicsWorld::operator=(PhysicsWorld &&) noexcept = default;

BodyId PhysicsWorld::add_box(Vec3f he, Vec3d pos, bool dynamic) {
    BodyInterface &bi = p_->ps.GetBodyInterface();
    BodyCreationSettings s(new BoxShape(JPH::Vec3(he.x, he.y, he.z)),
                           RVec3((Real)pos.x, (Real)pos.y, (Real)pos.z), JPH::Quat::sIdentity(),
                           dynamic ? EMotionType::Dynamic : EMotionType::Static,
                           dynamic ? detail::Layers::MOVING : detail::Layers::NON_MOVING);
    BodyID id = bi.CreateAndAddBody(s, dynamic ? EActivation::Activate : EActivation::DontActivate);
    p_->bodies.push_back(id);
    return static_cast<BodyId>(p_->bodies.size() - 1);
}

BodyId PhysicsWorld::add_sphere(float r, Vec3d pos, bool dynamic, Vec3f vel) {
    BodyInterface &bi = p_->ps.GetBodyInterface();
    BodyCreationSettings s(new SphereShape(r),
                           RVec3((Real)pos.x, (Real)pos.y, (Real)pos.z), JPH::Quat::sIdentity(),
                           dynamic ? EMotionType::Dynamic : EMotionType::Static,
                           dynamic ? detail::Layers::MOVING : detail::Layers::NON_MOVING);
    s.mLinearVelocity = JPH::Vec3(vel.x, vel.y, vel.z);
    BodyID id = bi.CreateAndAddBody(s, dynamic ? EActivation::Activate : EActivation::DontActivate);
    p_->bodies.push_back(id);
    return static_cast<BodyId>(p_->bodies.size() - 1);
}

void PhysicsWorld::optimize() { p_->ps.OptimizeBroadPhase(); }

void PhysicsWorld::step() { p_->ps.Update(1.0f / 60.0f, 1, &p_->temp, &p_->jobs); }

Transform PhysicsWorld::transform_of(BodyId id) const {
    const BodyInterface &bi = p_->ps.GetBodyInterfaceNoLock();
    BodyID b = p_->bodies[id];
    RVec3 pos = bi.GetCenterOfMassPosition(b);
    JPH::Quat r = bi.GetRotation(b);
    Transform t;
    t.position = { (double)pos.GetX(), (double)pos.GetY(), (double)pos.GetZ() };
    t.rotation = { r.GetX(), r.GetY(), r.GetZ(), r.GetW() };
    return t;
}

std::uint64_t PhysicsWorld::state_hash() const {
    const BodyInterface &bi = p_->ps.GetBodyInterfaceNoLock();
    // Ordem estável por índice; estáticos fora (sem MotionProperties).
    std::vector<BodyID> ids = p_->bodies;
    std::sort(ids.begin(), ids.end(), [](BodyID a, BodyID b) {
        return a.GetIndexAndSequenceNumber() < b.GetIndexAndSequenceNumber();
    });
    Hasher hh;
    for (BodyID b : ids) {
        if (bi.GetMotionType(b) == EMotionType::Static) continue;
        RVec3 p = bi.GetCenterOfMassPosition(b);
        JPH::Quat r = bi.GetRotation(b);
        JPH::Vec3 lv = bi.GetLinearVelocity(b), av = bi.GetAngularVelocity(b);
        hh.f((float)p.GetX()); hh.f((float)p.GetY()); hh.f((float)p.GetZ());
        hh.f(r.GetX()); hh.f(r.GetY()); hh.f(r.GetZ()); hh.f(r.GetW());
        hh.f(lv.GetX()); hh.f(lv.GetY()); hh.f(lv.GetZ());
        hh.f(av.GetX()); hh.f(av.GetY()); hh.f(av.GetZ());
    }
    return hh.h;
}

int PhysicsWorld::body_count() const { return (int)p_->bodies.size(); }

} // namespace nova
