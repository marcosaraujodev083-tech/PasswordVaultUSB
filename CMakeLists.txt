cmake_minimum_required(VERSION 3.16)
project(PasswordVault VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Diz ao CMake para processar os arquivos visuais do Qt automaticamente
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Encontra os pacotes do Qt 6
find_package(Qt6 REQUIRED COMPONENTS Widgets)

# Seus arquivos de código (repare que o main e a aplicação continuam aqui)
add_executable(PasswordVault
    src/main.cpp
    src/Aplication.cpp
    src/LoginWindow.cpp
    src/LoginWindow.h
    src/MainWindow.cpp
    src/MainWindow.h
    src/CadastroDialog.cpp
    src/CadastroDialog.h
    src/core/Vault.cpp
    src/core/VaultManager.cpp
    src/crypto/Crypto.cpp
    src/models/PasswordEntry.cpp
    src/storage/Storage.cpp
)

# Faz a ligação (link) do seu executável com as bibliotecas visuais do Qt
target_link_libraries(PasswordVault PRIVATE Qt6::Widgets)