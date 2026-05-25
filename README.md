# nova-m0-ci — espelho de CI do M0 do Projeto NOVA

Subconjunto **compilável** do engine NOVA (sem os docs de arquitetura), publicado
só para validar em CI o que não dá pra checar numa máquina Windows:

- O servidor headless (`nova-server`) compila no **Linux-Clang** (decisão D3: servidor Win+Linux).
- A **invariante headless** vale nos dois (servidor linka só `nova_core` + `nova_physics`).
- O determinismo do Jolt é **bit-a-bit entre Clang e MSVC** no nível do engine (não só no spike T2): o job `compare` confere `final state_hash` dos dois OS.

Matriz: `server-linux` (Ninja+Clang) e `server-win` (MSVC). Deps: EnTT via vcpkg (pré-instalado nos runners), Jolt via FetchContent com `CROSS_PLATFORM_DETERMINISTIC=ON`.

Repo canônico (privado) tem `docs/`, `spikes/`, e o resto do monorepo.
