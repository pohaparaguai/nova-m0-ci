add_executable(nova-server src/main.cpp)
set_target_properties(nova-server PROPERTIES NOVA_HEADLESS ON)
# Linka SÓ core + physics. Se alguém tentar puxar renderer/ui aqui, o guard
# nova_link aborta a configuração (invariante headless A8).
nova_link(nova-server PRIVATE nova::nova_core nova::nova_physics)
target_compile_features(nova-server PRIVATE cxx_std_20)
