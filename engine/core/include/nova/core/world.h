#pragma once
#include <entt/entt.hpp>
#include "components.h"

namespace nova {

// O mundo ECS do engine. EnTT (D13). Fino por design — sistemas operam sobre
// ele; a iteração em massa vai pra GPU (A1), aqui é mutação por tick.
using World = entt::registry;

inline EntityId to_id(entt::entity e) { return static_cast<EntityId>(entt::to_integral(e)); }

} // namespace nova
