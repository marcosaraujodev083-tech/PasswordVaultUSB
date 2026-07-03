#include "Vault.h"

// 1. Corrigido: Removido o espaço de 'Vault::' e adicionado o ponto '.' antes de push_back
void Vault::addEntry(const PasswordEntry& entry)
{
    entries.push_back(entry); 
}

// 2. Corrigido: Removido o espaço de 'std::' e de 'Vault::'
// Também ajustamos o retorno para bater exatamente com a declaração do seu Vault.h
std::vector<PasswordEntry> Vault::getEntries() const
{
    return entries;
}
