#pragma once
#include <cstdint>

namespace nova {

// Mundo em precisão dupla (C9): suporta mundos grandes sem perda de precisão.
struct Vec3d { double x = 0, y = 0, z = 0; };
struct Vec3f { float  x = 0, y = 0, z = 0; };
struct Quat  { float  x = 0, y = 0, z = 0, w = 1; };

using EntityId = std::uint32_t;
using BodyId   = std::uint32_t;   // handle de corpo físico (opaco p/ o resto do engine)

} // namespace nova
