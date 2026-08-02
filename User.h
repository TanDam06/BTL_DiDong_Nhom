#pragma once
#include <iostream>
#include <string>
#include <vector>

struct User {
    std::string username;
    std::string password;
    std::string displayName;
    std::string email;
    std::string avatarUrl;

    std::vector<std::string> friendsList;
    std::vector<std::string> friendRequests;
    std::vector<std::string> blockedUsers;
};