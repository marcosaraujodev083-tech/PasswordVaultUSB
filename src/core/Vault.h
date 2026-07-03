#pragma once
#include <vector>
#include "../models/PasswordEntry.h"

class Vault {
public:
    void addEntry(const PasswordEntry& entry);
    std::vector<PasswordEntry> getEntries() const; // Retorna o vetor de senhas

private:
    std::vector<PasswordEntry> entries;
};
