#include "hurbex/adapters/FilePicker.h"

#include <windows.h>
#include <shobjidl.h>
#include <wrl/client.h>

using Microsoft::WRL::ComPtr;

namespace hurbex {

FilePicker::FilePicker(void* owner, std::wstring pictures, std::wstring programs)
    : owner_(owner), pictures_(std::move(pictures)), programs_(std::move(programs)) {}

std::optional<std::filesystem::path> FilePicker::pickFile(FileKind kind, const std::filesystem::path& startFolder) {
    // The "Open" window is COM and wants a single-threaded apartment (the UI thread).
    const HRESULT init = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    const bool mustUninit = SUCCEEDED(init);
    std::optional<std::filesystem::path> chosen;
    {
        ComPtr<IFileOpenDialog> dialog;
        if (SUCCEEDED(CoCreateInstance(CLSID_FileOpenDialog, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&dialog)))) {
            const COMDLG_FILTERSPEC pictures{pictures_.c_str(), L"*.png;*.jpg;*.jpeg;*.bmp;*.gif;*.tif;*.tiff;*.webp"};
            const COMDLG_FILTERSPEC programs{programs_.c_str(), L"*.exe"};
            dialog->SetFileTypes(1, kind == FileKind::Picture ? &pictures : &programs);
            DWORD options = 0;
            if (SUCCEEDED(dialog->GetOptions(&options))) {
                dialog->SetOptions(options | FOS_FORCEFILESYSTEM | FOS_FILEMUSTEXIST | FOS_PATHMUSTEXIST);
            }
            ComPtr<IShellItem> folder;
            if (!startFolder.empty() &&
                SUCCEEDED(SHCreateItemFromParsingName(startFolder.c_str(), nullptr, IID_PPV_ARGS(&folder)))) {
                dialog->SetFolder(folder.Get());
            }
            ComPtr<IShellItem> result;
            PWSTR path = nullptr;
            if (SUCCEEDED(dialog->Show(static_cast<HWND>(owner_))) && SUCCEEDED(dialog->GetResult(&result)) &&
                SUCCEEDED(result->GetDisplayName(SIGDN_FILESYSPATH, &path))) {
                chosen = std::filesystem::path(path);
                CoTaskMemFree(path);
            }
        }
    }
    if (mustUninit) {
        CoUninitialize();
    }
    return chosen;
}

} // namespace hurbex
