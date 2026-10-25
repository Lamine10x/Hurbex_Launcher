hurbex_module(hurbex_adapter_audio SOURCES SoundPlayer.cpp DEPS hurbex_core)
target_include_directories(hurbex_adapter_audio PRIVATE "${MINIAUDIO_INCLUDE_DIR}")
