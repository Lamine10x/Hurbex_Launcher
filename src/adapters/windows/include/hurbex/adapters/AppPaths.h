#pragma once
// Dossiers de Hurbex sur le PC.

#include <filesystem>

namespace hurbex::paths {

std::filesystem::path dataDir();        // %LOCALAPPDATA%\Hurbex (créé si besoin)
std::filesystem::path programData();    // C:\ProgramData
std::filesystem::path executableDir();  // dossier de hurbex.exe (ui/ et assets/ y sont copiés)

} // namespace hurbex::paths
