#pragma once
#include <string>

struct PasswordEntry {
    std::string platform;
    std::string username;
    std::string password;
    std::string secretKey;
    std::string recoveryEmail;
    std::string phoneNumber;
};
