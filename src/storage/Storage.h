#pragma once

#include <vector>
#include <string>
#include "../models/PasswordEntry.h"

class Storage {
private:
    std::string filename;

public:
    Storage(const std::string& file) : filename(file) {}

    // Grava a lista de senhas criptografadas no arquivo JSON
    bool saveVault(const std::vector<PasswordEntry>& entries, const std::string& masterPassword);

    // Lê o arquivo JSON, descriptografa e retorna a lista de senhas
    std::vector<PasswordEntry> loadVault(const std::string& masterPassword);
};