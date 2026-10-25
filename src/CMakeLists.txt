# Ordre = ordre des couches : le cœur d'abord, l'application (qui assemble tout) en dernier.
add_subdirectory(core)
add_subdirectory(services)
add_subdirectory(platforms)
add_subdirectory(adapters)
if(WIN32)
    add_subdirectory(ui)
    add_subdirectory(app)
endif()
