cmake_minimum_required(VERSION 3.24)
project(NOVA CXX)

# D1: baseline C++23 (subset MSVC+Clang). Cai p/ 20 automaticamente se um
# toolchain não suportar 23 (ver nota no roadmap).
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED OFF)   # permite degradar sem quebrar o build
set(CMAKE_CXX_EXTENSIONS OFF)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(nova_helpers)

# --- Dependências ----------------------------------------------------------
# EnTT via vcpkg (D19, manifest em vcpkg.json).
find_package(EnTT CONFIG REQUIRED)

# Jolt via FetchContent — EXCEÇÃO justificada ao vcpkg: precisamos forçar
# CROSS_PLATFORM_DETERMINISTIC=ON (o port do vcpkg não expõe), confirmado
# essencial no spike T2. Mesmos flags do harness validado.
include(FetchContent)
set(CROSS_PLATFORM_DETERMINISTIC      ON  CACHE BOOL "" FORCE)
set(FLOATING_POINT_EXCEPTIONS_ENABLED OFF CACHE BOOL "" FORCE)
set(INTERPROCEDURAL_OPTIMIZATION      OFF CACHE BOOL "" FORCE)
set(USE_STATIC_MSVC_RUNTIME_LIBRARY   OFF CACHE BOOL "" FORCE)
set(TARGET_UNIT_TESTS       OFF CACHE BOOL "" FORCE)
set(TARGET_HELLO_WORLD      OFF CACHE BOOL "" FORCE)
set(TARGET_PERFORMANCE_TEST OFF CACHE BOOL "" FORCE)
set(TARGET_SAMPLES          OFF CACHE BOOL "" FORCE)
set(TARGET_VIEWER           OFF CACHE BOOL "" FORCE)
FetchContent_Declare(JoltPhysics
  GIT_REPOSITORY https://github.com/jrouwe/JoltPhysics.git
  GIT_TAG v5.5.0 SOURCE_SUBDIR Build)
FetchContent_MakeAvailable(JoltPhysics)

# --- Subsistemas -----------------------------------------------------------
add_subdirectory(engine/core)      # nova_core      (headless)
add_subdirectory(engine/physics)   # nova_physics   (headless)
add_subdirectory(apps/server)      # nova-server    (headless: core + physics)

# engine/renderer, engine/netcode, engine/scripting, apps/client e o backend
# entram nos próximos incrementos do M0/M1.

enable_testing()

# Regressão de determinismo (M0): pina o hash dourado da sim do servidor.
# T2 provou que o Jolt é bit-a-bit igual entre MSVC e Clang, então o golden
# vale nos 3 alvos; qualquer mudança que altere a sim quebra este teste.
add_test(NAME determinism_golden COMMAND nova-server --ticks 600)
set_tests_properties(determinism_golden PROPERTIES
  PASS_REGULAR_EXPRESSION "final state_hash=e224e80fd47fc132")

