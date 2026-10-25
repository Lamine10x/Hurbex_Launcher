#include "hurbex/adapters/SingleInstance.h"

#include <windows.h>

namespace hurbex {

SingleInstance::SingleInstance() {
    mutex_ = CreateMutexW(nullptr, TRUE, L"Local\\Hurbex.SingleInstance");
    first_ = mutex_ != nullptr && GetLastError() != ERROR_ALREADY_EXISTS;
    // TODO (semaine 6) : si !first_, envoyer les arguments (lien hurbex://) à la fenêtre déjà ouverte.
}

SingleInstance::~SingleInstance() {
    if (mutex_ != nullptr) {
        CloseHandle(static_cast<HANDLE>(mutex_));
    }
}

} // namespace hurbex
