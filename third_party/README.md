# Third-party code copied into the repository

| Folder | Origin | Version | Licence |
|---|---|---|---|
| `rmlui_backends/` | https://github.com/mikke89/RmlUi (folder Backends) | 6.3 | MIT (`LICENSE.txt`) |

Hurbex changes in this copy, each marked with a "Hurbex" comment:
- the interface size setting (`SetInterfaceScale` in `RmlUi_Backend.h`);
- no MSAA (`NUM_MSAA_SAMPLES` = 1 in `RmlUi_Renderer_DX11.h`);
- the window opens maximized, black until the first frame, with a minimum size and Hurbex's own icon (`RmlUi_Backend_Win32_DX11.cpp`).

The other libraries (RmlUi, FreeType, SQLite, yyjson, miniaudio, stb, Catch2) are **not** copied:
vcpkg downloads and builds them at the first build, at the versions pinned by `builtin-baseline`
in `vcpkg.json`.
