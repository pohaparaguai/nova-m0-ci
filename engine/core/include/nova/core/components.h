#pragma once
#include "types.h"

namespace nova {

// Componente de transform — vive no ECS de A1 (contrato C9). A3 escreve
// pós-tick e marca Replicated/NetInterpolated. Posição em double (mundo grande).
struct Transform {
    Vec3d position;
    Quat  rotation;
};

// Marcadores de rede (contrato C9). Tags vazias no ECS.
struct Replicated {};
struct NetInterpolated {};

// Liga uma entidade do ECS a um corpo físico (mapa NetworkEntityID->BodyID é de A3).
struct RigidBody { BodyId body = 0; };

} // namespace nova
