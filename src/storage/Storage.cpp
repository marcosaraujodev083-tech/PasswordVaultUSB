#include "Storage.h"
#include "../crypto/Crypto.h"
#include <fstream>
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

// Remove espaços, tabs e quebras de linha do início e fim da string
std::string trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

std::string escapeJsonString(const std::string& input) {
    std::string output;
    for (char c : input) {
        if (c == '"') output += "\\\"";
        else if (c == '\\') output += "\\\\";
        else if (c == '\n') output += "\\n";
        else if (c == '\r') output += "\\r";
        else output += c;
    }
    return output;
}

bool Storage::saveVault(const std::vector<PasswordEntry>& entries, const std::string& masterPassword) {
    std::ofstream file(filename);
    if (!file.is_open()) return false;

    std::string authCheck = Crypto::encrypt("cofre_valido", masterPassword);

    file << "{\n";
    file << "  \"auth_check\": \"" << escapeJsonString(authCheck) << "\",\n";
    file << "  \"entries\": [\n";

    for (size_t i = 0; i < entries.size(); ++i) {
        std::string encPlat  = Crypto::encrypt(entries[i].platform, masterPassword);
        std::string encUser  = Crypto::encrypt(entries[i].username, masterPassword);
        std::string encPass  = Crypto::encrypt(entries[i].password, masterPassword);
        std::string encSec   = Crypto::encrypt(entries[i].secretKey, masterPassword);
        std::string encRec   = Crypto::encrypt(entries[i].recoveryEmail, masterPassword);
        std::string encPhone = Crypto::encrypt(entries[i].phoneNumber, masterPassword);

        file << "    {\n";
        file << "      \"platform\": \""      << escapeJsonString(encPlat) << "\",\n";
        file << "      \"username\": \""      << escapeJsonString(encUser) << "\",\n";
        file << "      \"password\": \""      << escapeJsonString(encPass) << "\",\n";
        file << "      \"secretKey\": \""     << escapeJsonString(encSec) << "\",\n";
        file << "      \"recoveryEmail\": \"" << escapeJsonString(encRec) << "\",\n";
        file << "      \"phoneNumber\": \""   << escapeJsonString(encPhone) << "\"\n";
        file << "    }";

        if (i < entries.size() - 1) file << ",";
        file << "\n";
    }
    file << "  ]\n";
    file << "}\n";
    file.close();
    return true;
}

std::vector<PasswordEntry> Storage::loadVault(const std::string& masterPassword) {
    std::vector<PasswordEntry> entries;
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cout << "\n[ERRO] Arquivo de cofre 'vault.json' nao encontrado!\n";
        exit(0);
    }

    std::string line;
    PasswordEntry currentEntry;
    bool autenticado = false;
    bool checouAssinatura = false;

    auto unescape = [](const std::string& str) {
        std::string res;
        for (size_t i = 0; i < str.size(); ++i) {
            if (str[i] == '\\' && i + 1 < str.size()) {
                if (str[i+1] == '"' || str[i+1] == '\\') res += str[i+1];
                else if (str[i+1] == 'n') res += '\n';
                else if (str[i+1] == 'r') res += '\r';
                i++;
            } else {
                res += str[i];
            }
        }
        return res;
    };

    while (std::getline(file, line)) {
        std::string cleanLine = trim(line);

        size_t first = cleanLine.find(": \"");
        if (first != std::string::npos) {
            first += 3;
            size_t last = cleanLine.find("\"", first);

            if (last != std::string::npos && last > first) {
                std::string encryptedData = cleanLine.substr(first, last - first);

                if (cleanLine.find("\"auth_check\"") != std::string::npos) {
                    std::string decryptedAuth = Crypto::decrypt(unescape(encryptedData), masterPassword);
                    checouAssinatura = true;
                    if (decryptedAuth == "cofre_valido") {
                        autenticado = true;
                    } else {
                        file.close();
                        exit(0);
                    }
                }
                else if (cleanLine.find("\"platform\"") != std::string::npos) {
                    currentEntry.platform = Crypto::decrypt(unescape(encryptedData), masterPassword);
                }
                else if (cleanLine.find("\"username\"") != std::string::npos) {
                    currentEntry.username = Crypto::decrypt(unescape(encryptedData), masterPassword);
                }
                else if (cleanLine.find("\"password\"") != std::string::npos) {
                    currentEntry.password = Crypto::decrypt(unescape(encryptedData), masterPassword);
                }
                else if (cleanLine.find("\"secretKey\"") != std::string::npos) {
                    currentEntry.secretKey = Crypto::decrypt(unescape(encryptedData), masterPassword);
                }
                else if (cleanLine.find("\"recoveryEmail\"") != std::string::npos) {
                    currentEntry.recoveryEmail = Crypto::decrypt(unescape(encryptedData), masterPassword);
                }
                else if (cleanLine.find("\"phoneNumber\"") != std::string::npos) {
                    currentEntry.phoneNumber = Crypto::decrypt(unescape(encryptedData), masterPassword);
                    entries.push_back(currentEntry);
                }
            }
        }

        if (checouAssinatura && !autenticado) {
            file.close();
            return entries;
        }
    }

    file.close();
    return entries;
}