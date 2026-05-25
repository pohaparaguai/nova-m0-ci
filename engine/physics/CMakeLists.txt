nova_add_library(nova_physics HEADLESS)
target_sources(nova_physics PRIVATE src/physics_world.cpp)
target_include_directories(nova_physics PUBLIC include)
# nova_core público (API expõe tipos de core); Jolt PRIVATE (pimpl esconde).
nova_link(nova_physics PUBLIC nova::nova_core)
nova_link(nova_physics PRIVATE Jolt)
target_compile_features(nova_physics PUBLIC cxx_std_20)
