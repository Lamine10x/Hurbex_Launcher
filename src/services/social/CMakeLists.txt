# Module optionnel (v1.1). Activé avec -DHURBEX_WITH_SOCIAL=ON.
hurbex_module(hurbex_social SOURCES SocialService.cpp DEPS hurbex_core)
target_compile_definitions(hurbex_social PUBLIC HURBEX_WITH_SOCIAL=1)
