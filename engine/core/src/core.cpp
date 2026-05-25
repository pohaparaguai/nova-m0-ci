#include "nova/core/world.h"
#include "nova/core/loop.h"

namespace nova {
// Ponto de ancoragem do TU da lib + versão. Mantém nova_core como lib real
// (não header-only) e dá um símbolo p/ sanity de link.
const char *core_version() { return "nova-core 0.0.1"; }
} // namespace nova
