// nova-server — servidor dedicado headless (M0). Prova a invariante headless
// (linka só core + physics, sem renderer/UI) e a integração do Jolt
// determinístico na estrutura real do engine. Sim autoritativa de passo fixo.

#include "nova/core/loop.h"
#include "nova/core/log.h"
#include "nova/core/world.h"
#include "nova/physics/physics_world.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>

namespace nova { const char *core_version(); }

// Cena de stress determinística (pirâmides de caixas + esferas), igual em
// espírito ao harness T2 — agora via a API do engine.
static void build_scene(nova::PhysicsWorld &pw, int pyramids) {
    pw.add_box({100, 1, 100}, {0, -1, 0}, /*dynamic*/ false);   // chão
    int grid = (int)std::max(1.0, std::ceil(std::sqrt((double)pyramids)));
    int placed = 0;
    for (int gz = 0; gz < grid && placed < pyramids; ++gz)
        for (int gx = 0; gx < grid && placed < pyramids; ++gx, ++placed) {
            double ox = (gx - grid * 0.5) * 8.0, oz = (gz - grid * 0.5) * 8.0;
            for (int layer = 0; layer < 5; ++layer) {
                int count = 5 - layer;
                for (int i = 0; i < count; ++i)
                    pw.add_box({0.5f, 0.5f, 0.5f},
                               {ox + (i - count * 0.5) * 1.05, 0.5 + layer * 1.02, oz}, true);
            }
            pw.add_sphere(0.7f, {ox + 0.3, 12.0, oz}, true, {0, -5, 0});
        }
    pw.optimize();
}

int main(int argc, char **argv) {
    int ticks = 600, pyramids = 9;
    for (int i = 1; i < argc; ++i) {
        if (!std::strcmp(argv[i], "--ticks") && i + 1 < argc) ticks = std::atoi(argv[++i]);
        else if (!std::strcmp(argv[i], "--pyramids") && i + 1 < argc) pyramids = std::atoi(argv[++i]);
    }

    nova::log::info("%s — servidor headless", nova::core_version());
    nova::World world;                         // ECS pronto p/ entidades (M1+)
    nova::PhysicsWorld pw(/*threads*/ 4);
    build_scene(pw, pyramids);
    nova::log::info("cena: %d corpos. simulando %d ticks @ passo fixo 60Hz...",
                    pw.body_count(), ticks);

    nova::FixedStep clock(60.0);               // loop de passo fixo (C9)
    for (int t = 0; t < ticks; ++t) {
        pw.step();
        if (t % 100 == 0 || t == ticks - 1)
            nova::log::info("tick %4d  state_hash=%016llx", t,
                            (unsigned long long)pw.state_hash());
    }
    nova::log::info("final state_hash=%016llx (det. cross-platform validado no spike T2)",
                    (unsigned long long)pw.state_hash());
    (void)world;
    return 0;
}
