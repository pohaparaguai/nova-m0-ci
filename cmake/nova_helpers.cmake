# Helpers do build do NOVA + guarda da INVARIANTE HEADLESS (A8):
# render/UI nunca podem ser dependência (declarada) de um alvo headless.
# O servidor headless não compila se isso for violado; este guard pega cedo,
# na configuração, com mensagem clara.

define_property(TARGET PROPERTY NOVA_HEADLESS
  BRIEF_DOCS "Alvo que deve compilar sem renderer/UI"
  FULL_DOCS  "Se ON, nova_link recusa dependências marcadas client-only")

set_property(GLOBAL PROPERTY NOVA_CLIENT_ONLY "")

# Marca um alvo como client-only (renderer, ui, ...). Headless não pode linká-lo.
function(nova_mark_client_only tgt)
  set_property(GLOBAL APPEND PROPERTY NOVA_CLIENT_ONLY ${tgt})
endfunction()

# Cria uma static lib do engine. HEADLESS é opcional.
#   nova_add_library(nova_core HEADLESS)
function(nova_add_library name)
  cmake_parse_arguments(A "HEADLESS;CLIENT_ONLY" "" "" ${ARGN})
  add_library(${name} STATIC)
  add_library(nova::${name} ALIAS ${name})
  if(A_HEADLESS)
    set_target_properties(${name} PROPERTIES NOVA_HEADLESS ON)
  endif()
  if(A_CLIENT_ONLY)
    nova_mark_client_only(${name})
  endif()
endfunction()

# Link com checagem da invariante.
#   nova_link(nova-server PRIVATE nova::nova_core nova::nova_physics)
function(nova_link tgt scope)
  get_property(client_only GLOBAL PROPERTY NOVA_CLIENT_ONLY)
  get_property(is_headless TARGET ${tgt} PROPERTY NOVA_HEADLESS)
  foreach(dep ${ARGN})
    string(REPLACE "nova::" "" bare "${dep}")
    if(is_headless)
      list(FIND client_only ${bare} idx)
      if(NOT idx EQUAL -1)
        message(FATAL_ERROR
          "Invariante headless (A8) violada: alvo headless '${tgt}' nao pode depender de '${bare}' (client-only).")
      endif()
    endif()
  endforeach()
  target_link_libraries(${tgt} ${scope} ${ARGN})
endfunction()
