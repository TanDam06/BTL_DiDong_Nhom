#pragma once
#include <iostream>

class SettingsManager {
private:
    bool notificationsEnabled = true;
    bool darkMode = false;

public:
    void showSettingsScreen() {
        std::cout << "====== MAN HINH CAI DAT ======\n";
        std::cout << "1. Thong bao: " << (notificationsEnabled ? "ON" : "OFF") << "\n";
        std::cout << "2. Giao dien Toi (Dark Mode): " << (darkMode ? "ON" : "OFF") << "\n";
        std::cout << "==============================\n";
    }

    void toggleDarkMode() {
        darkMode = !darkMode;
        std::cout << "[Settings] Da chuyen sang che do " << (darkMode ? "Dark" : "Light") << "\n";
    }
};