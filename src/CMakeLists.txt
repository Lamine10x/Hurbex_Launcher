# Ordre = ordre des couches : le cœur d'abord, l'application (qui assemble tout) en dernier.
add_subdirectory(core)
add_subdirectory(services)
add_subdirectory(platforms)
add_subdirectory(adapters)
add_subdirectory(ui) # hurbex_ui_logic everywhere; hurbex_ui (RmlUi) on Windows only
if(WIN32)
    add_subdirectory(app)
endif()
