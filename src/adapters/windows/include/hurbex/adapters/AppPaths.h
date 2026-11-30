#pragma once
// Dossiers de Hurbex sur le PC.

#include <filesystem>
#include <vector>

namespace hurbex::paths {

std::filesystem::path dataDir();        // %LOCALAPPDATA%\Hurbex (créé si besoin)
std::filesystem::path programData();    // C:\ProgramData
std::filesystem::path executableDir();  // dossier de hurbex.exe (ui/ et assets/ y sont copiés)
std::vector<std::filesystem::path> fixedDrives(); // "C:\\", "D:\\"… (internal disks only, for the Xbox games)
// Folders of Windows and of the player that a game's saves folder may be inside of, but never be
// nor contain (SaveService): the profile, Documents, Desktop, Downloads, AppData, Program Files…
std::vector<std::filesystem::path> protectedFolders();

} // namespace hurbex::paths
