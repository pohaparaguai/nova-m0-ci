#pragma once
#include <cstdint>
#include <memory>
#include "nova/core/components.h"

namespace nova {

// Mundo de física autoritativa (A3) sobre Jolt, determinístico cross-platform
// (validado no spike T2). Pimpl: nenhum header do Jolt vaza pra fora.
class PhysicsWorld {
public:
    explicit PhysicsWorld(int threads = 4);
    ~PhysicsWorld();
    PhysicsWorld(PhysicsWorld &&) noexcept;
    PhysicsWorld &operator=(PhysicsWorld &&) noexcept;

    BodyId add_box(Vec3f half_extent, Vec3d pos, bool dynamic);
    BodyId add_sphere(float radius, Vec3d pos, bool dynamic, Vec3f velocity = {});
    void   optimize();                  // chamar após popular a cena
    void   step();                      // passo fixo 1/60 s, 1 collision step

    Transform     transform_of(BodyId) const;
    std::uint64_t state_hash() const;   // hash determinístico (regressão T2)
    int           body_count() const;

private:
    struct Impl;
    std::unique_ptr<Impl> p_;
};

} // namespace nova
