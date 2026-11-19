#include "hurbex/adapters/StartupEntries.h"

#include "hurbex/adapters/WindowsSystem.h" // toWide / toUtf8

#include <windows.h>

#include <array>
#include <cstring>
#include <string_view>

namespace hurbex {
namespace {

constexpr const wchar_t* kRun = L"Software\\Microsoft\\Windows\\CurrentVersion\\Run";
constexpr const wchar_t* kRun32 = L"Software\\WOW6432Node\\Microsoft\\Windows\\CurrentVersion\\Run";
constexpr const wchar_t* kApproved = L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\StartupApproved\\Run";
constexpr const wchar_t* kApproved32 =
    L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\StartupApproved\\Run32";

struct Source {
    HKEY hive;
    const wchar_t* run;
    const wchar_t* approved;
    std::string_view prefix; // start of the entry ids
    bool canChange;
};

const std::array<Source, 3> kSources = {{ // not constexpr: HKEY values are pointers
    {HKEY_CURRENT_USER, kRun, kApproved, "HKCU\\Run\\", true},
    {HKEY_LOCAL_MACHINE, kRun, kApproved, "HKLM\\Run\\", false},
    {HKEY_LOCAL_MACHINE, kRun32, kApproved32, "HKLM\\Run32\\", false},
}};

// StartupApproved: missing value = on; first byte odd (3) = off.
bool isApproved(HKEY hive, const wchar_t* key, const std::wstring& name) {
    std::array<BYTE, 12> data{};
    DWORD size = static_cast<DWORD>(data.size());
    if (RegGetValueW(hive, key, name.c_str(), RRF_RT_REG_BINARY, nullptr, data.data(), &size) != ERROR_SUCCESS ||
        size == 0) {
        return true;
    }
    return (data[0] & 1U) == 0;
}

} // namespace

std::vector<StartupEntry> StartupEntries::list() const {
    std::vector<StartupEntry> entries;
    for (const auto& source : kSources) {
        HKEY key = nullptr;
        if (RegOpenKeyExW(source.hive, source.run, 0, KEY_READ, &key) != ERROR_SUCCESS) {
            continue;
        }
        for (DWORD index = 0;; ++index) {
            std::wstring name(16383, L'\0'); // longest value name allowed by Windows
            auto nameLength = static_cast<DWORD>(name.size());
            DWORD type = 0;
            DWORD dataSize = 0;
            if (RegEnumValueW(key, index, name.data(), &nameLength, nullptr, &type, nullptr, &dataSize) !=
                ERROR_SUCCESS) {
                break;
            }
            name.resize(nameLength);
            if (type != REG_SZ && type != REG_EXPAND_SZ) {
                continue;
            }
            std::wstring command(dataSize / sizeof(wchar_t) + 1, L'\0');
            DWORD size = static_cast<DWORD>(command.size() * sizeof(wchar_t));
            if (RegGetValueW(key, nullptr, name.c_str(), RRF_RT_REG_SZ | RRF_RT_REG_EXPAND_SZ | RRF_NOEXPAND, nullptr,
                             command.data(), &size) != ERROR_SUCCESS) {
                continue;
            }
            command.resize(wcsnlen(command.c_str(), command.size()));
            StartupEntry e;
            e.name = toUtf8(name);
            e.id = std::string(source.prefix) + e.name;
            e.command = toUtf8(command);
            e.enabled = isApproved(source.hive, source.approved, name);
            e.canChange = source.canChange;
            entries.push_back(std::move(e));
        }
        RegCloseKey(key);
    }
    return entries;
}

bool StartupEntries::setEnabled(const std::string& id, bool enabled) {
    const std::string_view prefix = kSources[0].prefix; // only the current user's entries
    if (!id.starts_with(prefix)) {
        return false;
    }
    const std::wstring name = toWide(std::string_view(id).substr(prefix.size()));
    // The entry must exist in Run (never create anything).
    if (RegGetValueW(HKEY_CURRENT_USER, kRun, name.c_str(), RRF_RT_REG_SZ | RRF_RT_REG_EXPAND_SZ, nullptr, nullptr,
                     nullptr) != ERROR_SUCCESS) {
        return false;
    }
    // Same 12 bytes as the Task Manager: state, then the time of the change (FILETIME).
    std::array<BYTE, 12> data{};
    data[0] = enabled ? 0x02 : 0x03;
    if (!enabled) {
        FILETIME now{};
        GetSystemTimeAsFileTime(&now);
        std::memcpy(&data[4], &now, sizeof(now));
    }
    return RegSetKeyValueW(HKEY_CURRENT_USER, kApproved, name.c_str(), REG_BINARY, data.data(),
                           static_cast<DWORD>(data.size())) == ERROR_SUCCESS;
}

} // namespace hurbex
