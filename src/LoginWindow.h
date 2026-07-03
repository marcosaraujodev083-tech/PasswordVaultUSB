#pragma once

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>

class LoginWindow : public QWidget {
    Q_OBJECT

public:
    explicit LoginWindow(QWidget *parent = nullptr);

private slots:
    void handleLogin(); // Função que será chamada quando clicar no botão

private:
    QLineEdit *passwordInput;
    QPushButton *loginButton;
    QLabel *statusLabel;
};