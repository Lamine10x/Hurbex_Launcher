#pragma once
// Icône dans la barre des tâches (F-NO-02/03) : clic = ouvrir, clic droit = menu
// (profil, 3 derniers jeux, « launchers ouverts pour rien », Amis, Notifications,
// Hors ligne, Paramètres, Quitter). Le menu est dessiné par RmlUi. (Semaine 6)

namespace hurbex {

class TrayIcon {
public:
    explicit TrayIcon(void* windowHandle); // HWND de la fenêtre Hurbex
    ~TrayIcon();
    TrayIcon(const TrayIcon&) = delete;
    TrayIcon& operator=(const TrayIcon&) = delete;

    void show();
    void hide();

private:
    void* hwnd_ = nullptr;
    bool visible_ = false;
};

} // namespace hurbex
