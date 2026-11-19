#pragma once
// Dossiers de Hurbex sur le PC.

#include <filesystem>
#include <vector>

namespace hurbex::paths {

std::filesystem::path dataDir();        // %LOCALAPPDATA%\Hurbex (créé si besoin)
std::filesystem::path programData();    // C:\ProgramData
std::filesystem::path executableDir();  // dossier de hurbex.exe (ui/ et assets/ y sont copiés)
std::vector<std::filesystem::path> fixedDrives(); // "C:\\", "D:\\"… (internal disks only, for the Xbox games)

} // namespace hurbex::paths
