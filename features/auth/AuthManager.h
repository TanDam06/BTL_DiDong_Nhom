#pragma once
#include "../../User.h"
#include <map>

class AuthManager {
private:
    std::map<std::string, User> mockDatabase;
    User* currentUser = nullptr;
    bool isLoggedInState = false;

public:
    void showSplashScreen() {
        std::cout << "====================================\n";
        std::cout << "      LOADING APP... (Splash)       \n";
        std::cout << "====================================\n";
    }

    bool registerUser(std::string email, std::string password, std::string username) {
        if (mockDatabase.find(username) != mockDatabase.end()) {
            std::cout << "[Auth] Loi: Username nay da ton tai!\n";
            return false;
        }
        User newUser;
        newUser.email = email;
        newUser.password = password;
        newUser.username = username;
        newUser.displayName = "New User";
        
        mockDatabase[username] = newUser;
        std::cout << "[Auth] Dang ky thanh cong cho email: " << email << "\n";
        return true;
    }

    bool login(std::string username, std::string password) {
        if (mockDatabase.find(username) != mockDatabase.end()) {
            if (mockDatabase[username].password == password) {
                currentUser = &mockDatabase[username];
                isLoggedInState = true;
                std::cout << "[Auth] Dang nhap thanh cong! Xin chao " << currentUser->displayName << "\n";
                return true;
            }
        }
        std::cout << "[Auth] Loi: Sai tai khoan hoac mat khau.\n";
        return false;
    }

    bool loginGoogle(std::string googleEmail) {
        std::cout << "[Auth] Dang goi API Google Login...\n";
        std::string mockUsername = "gg_" + googleEmail;
        if (mockDatabase.find(mockUsername) == mockDatabase.end()) {
            registerUser(googleEmail, "social_login_dummy", mockUsername);
        }
        return login(mockUsername, "social_login_dummy");
    }

    void logout() {
        if (currentUser) {
            std::cout << "[Auth] " << currentUser->username << " da dang xuat.\n";
            currentUser = nullptr;
            isLoggedInState = false;
        }
    }

    void forgotPassword(std::string email) {
        std::cout << "[Auth] Da gui link reset mat khau vao email: " << email << " (Gia lap)\n";
    }

    bool isLoggedIn() {
        return isLoggedInState;
    }

    User* getCurrentUser() {
        return currentUser;
    }
    
    User* getUserFromDB(std::string username) {
        if (mockDatabase.find(username) != mockDatabase.end()) {
            return &mockDatabase[username];
        }
        return nullptr;
    }
};