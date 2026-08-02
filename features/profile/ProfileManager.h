#pragma once
#include "../../User.h"
#include "../auth/AuthManager.h"

class ProfileManager {
private:
    User* currentUser;

public:
    ProfileManager(User* user) : currentUser(user) {}

    void updateProfile(std::string newDisplayName, std::string newAvatarUrl) {
        if (!currentUser) return;
        
        currentUser->displayName = newDisplayName;
        currentUser->avatarUrl = newAvatarUrl;
        std::cout << "[Profile] Cap nhat ho so thanh cong!\n";
        std::cout << "- Ten moi: " << currentUser->displayName << "\n";
        std::cout << "- Avatar: " << currentUser->avatarUrl << "\n";
    }

    void searchUser(std::string searchUsername, AuthManager& authDb) {
        User* found = authDb.getUserFromDB(searchUsername);
        if (found) {
            std::cout << "[Profile] Tim thay user: " << found->displayName << " (" << found->username << ")\n";
        } else {
            std::cout << "[Profile] Khong tim thay ai co username la: " << searchUsername << "\n";
        }
    }
};