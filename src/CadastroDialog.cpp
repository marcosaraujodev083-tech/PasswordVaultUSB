#include "CadastroDialog.h"
#include <QFormLayout>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QMessageBox>

CadastroDialog::CadastroDialog(QWidget *parent) : QDialog(parent) {
    setWindowTitle("Cadastrar Novas Credenciais");
    resize(400, 250);

    // Criação dos campos de texto
    txtPlatform = new QLineEdit(this);
    txtUsername = new QLineEdit(this);

    txtPassword = new QLineEdit(this);
    // AJUSTE 1: Definido como Normal para a senha ficar VISÍVEL enquanto digita
    txtPassword->setEchoMode(QLineEdit::Normal);

    txtSecretKey = new QLineEdit(this);
    txtRecoveryEmail = new QLineEdit(this);

    txtPhoneNumber = new QLineEdit(this);
    // AJUSTE 2: Máscara para celular BR (DD) 9XXXX-XXXX.
    // O '9' exige um número de 0 a 9. Os caracteres ( ) e - são automáticos.
    txtPhoneNumber->setInputMask("(99) 99999-9999");

    // Organização em formato de formulário
    QFormLayout *formLayout = new QFormLayout();
    formLayout->addRow("Plataforma:", txtPlatform);
    formLayout->addRow("Usuário/E-mail:", txtUsername);
    formLayout->addRow("Senha:", txtPassword);
    formLayout->addRow("Chave Secreta:", txtSecretKey);
    formLayout->addRow("E-mail de Recuperação:", txtRecoveryEmail);
    formLayout->addRow("Telefone da Conta:", txtPhoneNumber);

    // Botões de ação
    btnSalvar = new QPushButton("Salvar", this);
    btnCancelar = new QPushButton("Cancelar", this);

    QHBoxLayout *botoesLayout = new QHBoxLayout();
    botoesLayout->addWidget(btnSalvar);
    botoesLayout->addWidget(btnCancelar);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addLayout(formLayout);
    mainLayout->addLayout(botoesLayout);

    // Conexões nativas do QDialog para fechar a tela ao clicar
    connect(btnSalvar, &QPushButton::clicked, this, &QDialog::accept);
    connect(btnCancelar, &QPushButton::clicked, this, &QDialog::reject);
}

PasswordEntry CadastroDialog::getEntry() const {
    PasswordEntry entry;
    entry.platform = txtPlatform->text().toStdString();
    entry.username = txtUsername->text().toStdString();
    entry.password = txtPassword->text().toStdString();
    entry.secretKey = txtSecretKey->text().toStdString();
    entry.recoveryEmail = txtRecoveryEmail->text().toStdString();

    // Se o usuário não digitar nada, a máscara pode retornar apenas "() -"
    // Vamos limpar para salvar vazio caso ele não preencha o telefone
    std::string phone = txtPhoneNumber->text().toStdString();
    if (phone == "() -") {
        entry.phoneNumber = "";
    } else {
        entry.phoneNumber = phone;
    }

    return entry;
}