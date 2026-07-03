# 🔐 PasswordVault

Um gerenciador de senhas seguro, leve e offline desenvolvido em **C++** utilizando **Qt 6**.

O PasswordVault foi criado com foco em privacidade e simplicidade, permitindo armazenar credenciais de forma criptografada sem depender de serviços em nuvem.

---

## ✨ Funcionalidades

- 🔒 Armazenamento seguro de senhas
- 🔑 Criptografia dos dados
- 👤 Cadastro de múltiplas credenciais
- 🔍 Pesquisa rápida
- 📋 Copiar usuário e senha para a área de transferência
- 🖥️ Interface com Qt
- 💾 Funcionamento totalmente offline
- 🚀 Execução portátil através de pendrive (Linux)

---

## 🛠️ Tecnologias

- C++
- Qt 6
- CMake
- JSON
- Linux

---

## 📂 Estrutura do projeto

```text
PasswordVault/
├── src/
├── include/
├── resources/
├── build/
├── CMakeLists.txt
└── README.md
```

---

## 🚀 Compilação

### Dependências

Ubuntu / Linux Mint

```bash
sudo apt update

sudo apt install \
    build-essential \
    cmake \
    qt6-base-dev \
    qt6-tools-dev \
    qt6-tools-dev-tools
```

### Clonar

```bash
git clone https://github.com/SEU-USUARIO/PasswordVault.git

cd PasswordVault
```

### Compilar

```bash
mkdir build

cd build

cmake ..

make -j$(nproc)
```

### Executar

```bash
./PasswordVault
```

---

## 💾 Executando pelo pendrive

O projeto foi desenvolvido para também funcionar diretamente de um dispositivo USB.

Após copiar o executável para um pendrive Linux (EXT4), basta executar:

```bash
./PasswordVault
```

É possível configurar a abertura automática ao conectar o pendrive utilizando um serviço do `systemd` ou monitoramento via `udev`.

---

## 🔐 Segurança

- Os dados permanecem apenas no dispositivo local.
- Nenhuma informação é enviada para servidores.
- Funcionamento 100% offline.
- Controle total do usuário sobre os arquivos.

---

## 📌 Roadmap

- [x] Cadastro de senhas
- [x] Edição de registros
- [x] Exclusão de registros
- [x] Persistência em JSON
- [x] Pesquisa
- [ ] Criptografia AES-256
- [ ] Geração automática de senhas
- [ ] Categorias
- [ ] Backup criptografado
- [ ] Autenticação por chave USB
- [ ] Bloqueio automático por inatividade
- [ ] Suporte para Windows
- [ ] Exportação/Importação

---

## 🤝 Contribuições

Contribuições são bem-vindas.

Caso encontre algum problema, abra uma **Issue** ou envie um **Pull Request**.

---

## 📄 Licença

Este projeto está licenciado sob a licença MIT.

---

## 👨‍💻 Autor

**Marcos Araújo**

Desenvolvedor de Software

GitHub:
https://github.com/marcosaraujodev083-tech