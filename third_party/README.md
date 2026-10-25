# Code tiers copié dans le dépôt

| Dossier | Origine | Version | Licence |
|---|---|---|---|
| rmlui_backends/ | https://github.com/mikke89/RmlUi (dossier Backends) | 6.3 | MIT (LICENSE.txt) |

Les autres bibliothèques (RmlUi, FreeType, SQLite, yyjson, miniaudio, stb, Catch2)
ne sont PAS copiées : vcpkg les télécharge et les compile à la première
compilation, aux versions figées par `builtin-baseline` dans `vcpkg.json`.
