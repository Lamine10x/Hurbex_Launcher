hurbex_module(hurbex_adapter_audio SOURCES SoundPlayer.cpp DEPS hurbex_core)
# stb_vorbis.c (Vorbis decoder for the .ogg sounds) comes with vcpkg's "stb" package.
target_include_directories(hurbex_adapter_audio SYSTEM PRIVATE "${MINIAUDIO_INCLUDE_DIR}" "${Stb_INCLUDE_DIR}")
target_compile_options(hurbex_adapter_audio PRIVATE /external:W0 /external:anglebrackets)
