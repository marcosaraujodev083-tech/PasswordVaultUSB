<div align="center">

<pre style="font-family: monospace; background: transparent; border: none; padding: 0; margin: 0; white-space: pre-wrap;">
===================================================================
                       PASSWORD VAULT
  Gerenciador de senhas seguro, leve e offline em C++ / Qt 6
===================================================================
</pre>

[![C++](https://img.shields.io/badge/C++-17/20-00599C?style=flat-square&logo=c%2B%2B&logoColor=white)](https://isocpp.org/)
[![Qt 6](https://img.shields.io/badge/Qt-6.x-41CD52?style=flat-square&logo=qt&logoColor=white)](https://www.qt.io/)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg?style=flat-square)](https://opensource.org/licenses/MIT)

</div>

<div align="left">
<pre style="font-family: monospace; background: transparent; border: none; padding: 0; margin: 0; white-space: pre-wrap;">
<b>SOBRE O PROJETO</b>

O <b>PasswordVault</b> é um gerenciador de credenciais desenvolvido com foco em total privacidade, portabilidade e baixa pegada de memória. Ele armazena seus dados de forma criptografada localmente, sem dependência de nuvem ou serviços terceiros. Ideal para execução direta via pendrive em sistemas Linux.


<b>[01] FUNCIONALIDADES</b>

[x] Armazenamento seguro e local de credenciais
[x] Criptografia de dados de ponta a ponta
[x] Cadastro, edição e busca rápida de contas
[x] Copia rápida (usuário/senha) para a área de transferência
[x] Interface gráfica nativa e fluida com Qt 6
[x] Funcionamento 100% offline (Zero telemetria/nuvem)
[x] Execução portátil através de pendrive/mídia removível


<b>[02] TECNOLOGIAS</b>

- <b>Linguagem:</b> C++ (C++17 / C++20)
- <b>Framework GUI:</b> Qt 6
- <b>Build System:</b> CMake
- <b>Persistência:</b> JSON Criptografado
- <b>Ambiente Alvo:</b> Linux (Ubuntu / Mint / Arch / Debian)


<b>[03] ESTRUTURA DO PROJETO</b>

PasswordVault/
├── src/            --> Implementação dos módulos e UI
├── include/        --> Headers (.h / .hpp)
├── resources/      --> Ícones, temas e assets
├── build/          --> Diretório de compilação
├── CMakeLists.txt  --> Configuração de build do CMake
└── README.md       --> Documentação
</pre>

---

## 🛠️ Compilação e Instalação

### 1. Instalar Dependências (Ubuntu / Linux Mint)

```bash
sudo apt update
sudo apt install -y build-essential cmake qt6-base-dev qt6-tools-dev qt6-tools-dev-tools

# Clonar repositório
git clone https://github.com/marcosaraujodev083-tech/PasswordVault.git
cd PasswordVault

# Criar build e compilar
mkdir build && cd build
cmake ..
make -j$(nproc)

# Executar
./PasswordVault


Marcos Araújo

Engenheiro de Software
