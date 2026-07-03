#include "LoginWindow.h"
#include "storage/Storage.h"
#include <QVBoxLayout>
#include <QMessageBox>
#include "MainWindow.h" // Inclui o cabeçalho da janela principal

LoginWindow::LoginWindow(QWidget *parent) : QWidget(parent) {
    // Define o título e tamanho da janela
    setWindowTitle("Password Vault - Desbloquear");
    resize(350, 150);

    // Cria os componentes visuais
    QLabel *titleLabel = new QLabel("Digite a sua Senha Mestra:", this);
    passwordInput = new QLineEdit(this);
    passwordInput->setEchoMode(QLineEdit::Password); // Mascara a senha com bolinhas (●●●●)

    loginButton = new QPushButton("Desbloquear", this);
    statusLabel = new QLabel("", this);

    // Organiza os componentes um embaixo do outro (Layout Vertical)
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(titleLabel);
    layout->addWidget(passwordInput);
    layout->addWidget(loginButton);
    layout->addWidget(statusLabel);

    // Conecta o clique do botão à função de validação (handleLogin)
    connect(loginButton, &QPushButton::clicked, this, &LoginWindow::handleLogin);
}

void LoginWindow::handleLogin() {
    std::string masterPassword = passwordInput->text().toStdString();

    if (masterPassword.empty()) {
        QMessageBox::warning(this, "Aviso", "A senha nao pode estar vazia!");
        return;
    }

    Storage storage("vault.json");

    // Tentamos carregar o cofre. Se a senha estiver errada,
    // a trava do seu Storage.cpp vai fechar o programa automaticamente.
    auto entries = storage.loadVault(masterPassword);

    // Se passou pela trava do Storage.cpp, significa que a senha está 100% correta!
    QMessageBox::information(this, "Sucesso", "Cofre desbloqueado com sucesso!");

    // Cria a janela principal passando a senha mestra validada
    MainWindow *mainWin = new MainWindow(masterPassword);

    // Garante que o Qt libere a memória da janela principal quando ela for fechada pelo usuário
    mainWin->setAttribute(Qt::WA_DeleteOnClose);

    // Exibe a janela principal
    mainWin->show();

    // Fecha apenas a janela de login atual
    this->close();
}