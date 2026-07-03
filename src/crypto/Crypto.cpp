#include "Crypto.h"

std::string Crypto::encrypt(const std::string& plainText, const std::string& masterPassword) {
    std::string result = plainText;
    if (masterPassword.empty()) return plainText;

    for (size_t i = 0; i < plainText.size(); ++i) {
        result[i] = plainText[i] ^ masterPassword[i % masterPassword.size()];
    }
    return result;
}

std::string Crypto::decrypt(const std::string& cipherText, const std::string& masterPassword) {
    return encrypt(cipherText, masterPassword);
}