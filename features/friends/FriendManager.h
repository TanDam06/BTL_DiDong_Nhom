#pragma once
#include "../../User.h"
#include "../auth/AuthManager.h"
#include <algorithm>

class FriendManager {
private:
    User* currentUser;
    AuthManager& authManager;

public:
    FriendManager(User* user, AuthManager& auth) : currentUser(user), authManager(auth) {}

    void sendFriendRequest(std::string targetUsername) {
        if (!currentUser) return;
        
        if (currentUser->friendsList.size() >= 20) {
            std::cout << "[Friends] Loi: Danh sach ban be da dat toi da (20 nguoi). Khong the gui them!\n";
            return;
        }

        User* targetUser = authManager.getUserFromDB(targetUsername);
        if (targetUser) {
            targetUser->friendRequests.push_back(currentUser->username);
            std::cout << "[Friends] Da gui loi moi ket ban toi: " << targetUsername << "\n";
        } else {
            std::cout << "[Friends] Nguoi dung khong ton tai.\n";
        }
    }

    void acceptFriendRequest(std::string requesterUsername) {
        if (!currentUser) return;

        if (currentUser->friendsList.size() >= 20) {
            std::cout << "[Friends] Ban full ban be roi (20). Phai xoa ai do truoc khi dong y!\n";
            return;
        }

        auto it = std::find(currentUser->friendRequests.begin(), currentUser->friendRequests.end(), requesterUsername);
        if (it != currentUser->friendRequests.end()) {
            currentUser->friendRequests.erase(it);
            
            currentUser->friendsList.push_back(requesterUsername);
            User* requester = authManager.getUserFromDB(requesterUsername);
            if(requester) requester->friendsList.push_back(currentUser->username);

            std::cout << "[Friends] Da chap nhan ket ban voi: " << requesterUsername << "\n";
        }
    }

    void viewFriendsList() {
        if (!currentUser) return;
        std::cout << "--- Danh sach ban be (" << currentUser->friendsList.size() << "/20) ---\n";
        for (const auto& f : currentUser->friendsList) {
            std::cout << "- " << f << "\n";
        }
        std::cout << "---------------------------------\n";
    }

    void unfriend(std::string targetUsername) {
        if (!currentUser) return;
        auto it = std::find(currentUser->friendsList.begin(), currentUser->friendsList.end(), targetUsername);
        if (it != currentUser->friendsList.end()) {
            currentUser->friendsList.erase(it);
            std::cout << "[Friends] Da huy ket ban voi: " << targetUsername << "\n";
        }
    }

    void blockUser(std::string targetUsername) {
        if (!currentUser) return;
        unfriend(targetUsername);
        currentUser->blockedUsers.push_back(targetUsername);
        std::cout << "[Friends] Da chan nguoi dung: " << targetUsername << "\n";
    }
};