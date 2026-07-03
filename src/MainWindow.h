#pragma once

#include <QMainWindow>
#include <QListWidget>
#include <QPushButton>
#include <QLabel>
#include <vector>
#include "models/PasswordEntry.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(std::string masterPassword, QWidget *parent = nullptr);

private slots:
    void carregarPlataformas();
    void mostrarDetalhesConta(QListWidgetItem *item);
    void abrirFormularioCadastro();

private:
    std::string m_masterPassword;
    QListWidget *listaPlataformas;
    QLabel *detalhesLabel;
    QPushButton *btnCadastrar;
};