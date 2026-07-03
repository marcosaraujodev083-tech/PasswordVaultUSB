#pragma once

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include "models/PasswordEntry.h"

class CadastroDialog : public QDialog {
    Q_OBJECT

public:
    explicit CadastroDialog(QWidget *parent = nullptr);
    PasswordEntry getEntry() const; // Retorna os dados preenchidos

private:
    QLineEdit *txtPlatform;
    QLineEdit *txtUsername;
    QLineEdit *txtPassword;
    QLineEdit *txtSecretKey;
    QLineEdit *txtRecoveryEmail;
    QLineEdit *txtPhoneNumber;
    QPushButton *btnSalvar;
    QPushButton *btnCancelar;
};