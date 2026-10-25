# hurbex_module(<cible> SOURCES ... [DEPS ...] [PRIVATE_DEPS ...])
#
# Crée un module = une bibliothèque statique. Ses en-têtes publics sont dans
# <dossier>/include/hurbex/... ; un module ne voit QUE les en-têtes des modules
# listés dans DEPS. Un mauvais #include ne compile donc pas : c'est ce qui
# garde les couches propres (core <- services <- ui).
function(hurbex_module target)
    cmake_parse_arguments(ARG "" "" "SOURCES;DEPS;PRIVATE_DEPS" ${ARGN})
    add_library(${target} STATIC ${ARG_SOURCES})
    target_include_directories(${target} PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
    target_link_libraries(${target} PUBLIC ${ARG_DEPS} PRIVATE ${ARG_PRIVATE_DEPS})
    hurbex_set_warnings(${target})
endfunction()

# Une plateforme de jeux = un module qui dépend seulement du cœur.
function(hurbex_platform name)
    hurbex_module(hurbex_platform_${name} SOURCES ${ARGN} DEPS hurbex_core)
endfunction()
