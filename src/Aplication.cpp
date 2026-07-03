#include "Aplication.h"
#include <iostream>
#include <string>
#include <vector>
#include <map>

#include "models/PasswordEntry.h"
#include "core/Vault.h"
#include "storage/Storage.h"

void Aplication::run() {
    std::string masterPassword;
    std::cout << "=== BEM-VINDO AO PASSWORD VAULT ===\n";
    std::cout << "Digite a sua Senha Mestra: ";
    std::cin >> masterPassword;
    std::cin.ignore(); // Limpa o buffer do teclado

    Storage storage("vault.json");
    Vault vault;

    // Carrega as senhas existentes salvas no JSON
    std::vector<PasswordEntry> entries = storage.loadVault(masterPassword);
    for (const auto& entry : entries) {
        vault.addEntry(entry);
    }

    int opcao = 0;
    while (opcao != 3) {
        std::cout << "\n--- MENU PRINCIPAL ---\n";
        std::cout << "1. Cadastrar Nova Senha\n";
        std::cout << "2. Visualizar Contas Salvas\n";
        std::cout << "3. Sair\n";
        std::cout << "Escolha uma opcao: ";
        std::cin >> opcao;
        std::cin.ignore();

        if (opcao == 1) {
            PasswordEntry newEntry;
            std::cout << "\n--- CADASTRO DE CREDENCIAIS ---\n";
            std::cout << "Plataforma (ex: Instagram, Facebook): ";
            std::getline(std::cin, newEntry.platform);
            std::cout << "Usuário ou E-mail principal: ";
            std::getline(std::cin, newEntry.username);
            std::cout << "Senha: ";
            std::getline(std::cin, newEntry.password);
            std::cout << "Chave Secreta (pressione Enter se nao houver): ";
            std::getline(std::cin, newEntry.secretKey);
            std::cout << "E-mail de Recuperação: ";
            std::getline(std::cin, newEntry.recoveryEmail);
            std::cout << "Número de Telefone da conta: ";
            std::getline(std::cin, newEntry.phoneNumber);

            vault.addEntry(newEntry);

            // Salva imediatamente no arquivo criptografado
            if (storage.saveVault(vault.getEntries(), masterPassword)) {
                std::cout << "\n[Sucesso] Conta cadastrada e protegida!\n";
            }

        } else if (opcao == 2) {
            std::vector<PasswordEntry> currentEntries = vault.getEntries();
            if (currentEntries.empty()) {
                std::cout << "\nNenhuma senha cadastrada ainda.\n";
                continue;
            }

            // Agrupa as contas por Plataforma usando um std::map
            // Chave: Nome da Plataforma -> Valor: Lista de contas pertencentes a ela
            std::map<std::string, std::vector<PasswordEntry>> agrupado;
            for (const auto& e : currentEntries) {
                agrupado[e.platform].push_back(e);
            }

            // Lista as plataformas únicas disponíveis
            std::cout << "\n--- PLATAFORMAS DISPONÍVEIS ---\n";
            std::vector<std::string> listaPlataformas;
            int index = 1;
            for (const auto& par : agrupado) {
                std::cout << index << ". " << par.first << " (" << par.second.size() << " conta(s))\n";
                listaPlataformas.push_back(par.first);
                index++;
            }

            std::cout << "Escolha o numero da plataforma para ver as contas: ";
            int escolhaPlat;
            std::cin >> escolhaPlat;
            std::cin.ignore();

            if (escolhaPlat > 0 && escolhaPlat <= listaPlataformas.size()) {
                std::string platSelecionada = listaPlataformas[escolhaPlat - 1];
                auto& contas = agrupado[platSelecionada];

                std::cout << "\n--- CONTAS EM " << platSelecionada << " ---\n";
                for (size_t i = 0; i < contas.size(); ++i) {
                    std::cout << i + 1 << ". Usuário: " << contas[i].username << "\n";
                }

                std::cout << "Escolha o numero da conta para ver os detalhes completos: ";
                int escolhaConta;
                std::cin >> escolhaConta;
                std::cin.ignore();

                if (escolhaConta > 0 && escolhaConta <= contas.size()) {
                    PasswordEntry detalhes = contas[escolhaConta - 1];
                    std::cout << "\n===============================\n";
                    std::cout << "Plataforma: " << detalhes.platform << "\n";
                    std::cout << "Usuário:    " << detalhes.username << "\n";
                    std::cout << "Senha:      " << detalhes.password << "\n";
                    std::cout << "Key Secreta:" << (detalhes.secretKey.empty() ? " N/A" : " " + detalhes.secretKey) << "\n";
                    std::cout << "Recuperação:" << detalhes.recoveryEmail << "\n";
                    std::cout << "Telefone:   " << detalhes.phoneNumber << "\n";
                    std::cout << "===============================\n";
                } else {
                    std::cout << "Opção inválida.\n";
                }
            } else {
                std::cout << "Opção inválida.\n";
            }
        }
    }
    std::cout << "\nCofre fechado com segurança. Até logo!\n";
}