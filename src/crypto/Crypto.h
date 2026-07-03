#pragma once
#include <string>

class Crypto {
public:
    static std::string encrypt(const std::string& plainText, const std::string& masterPassword);
    static std::string decrypt(const std::string& cipherText, const std::string& masterPassword);
};