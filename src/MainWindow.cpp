#include "MainWindow.h"
#include "storage/Storage.h"
#include "CadastroDialog.h" // Inclui a janela de cadastro
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QWidget>
#include <QMessageBox>      // Para mostrar avisos de sucesso/erro
#include <map>

MainWindow::MainWindow(std::string masterPassword, QWidget *parent)
    : QMainWindow(parent), m_masterPassword(masterPassword) {

    setWindowTitle("Password Vault - Suas Senhas");
    resize(600, 400);

    // Componentes centrais
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    listaPlataformas = new QListWidget(centralWidget);
    detalhesLabel = new QLabel("Selecione uma plataforma para ver os detalhes.", centralWidget);
    detalhesLabel->setWordWrap(true);

    btnCadastrar = new QPushButton("+ Cadastrar Nova Senha", centralWidget);

    // Layout do lado esquerdo (Lista + Botão de cadastro)
    QVBoxLayout *layoutEsquerdo = new QVBoxLayout();
    layoutEsquerdo->addWidget(listaPlataformas);
    layoutEsquerdo->addWidget(btnCadastrar);

    // Layout principal (Junta o lado esquerdo com o lado direito de detalhes)
    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);
    mainLayout->addLayout(layoutEsquerdo, 1);
    mainLayout->addWidget(detalhesLabel, 2);

    // Conectar os eventos dos cliques
    connect(listaPlataformas, &QListWidget::itemClicked, this, &MainWindow::mostrarDetalhesConta);

    // Ativa a ação do botão de cadastro
    connect(btnCadastrar, &QPushButton::clicked, this, &MainWindow::abrirFormularioCadastro);

    carregarPlataformas();
}

void MainWindow::carregarPlataformas() {
    listaPlataformas->clear();
    Storage storage("vault.json");
    auto entries = storage.loadVault(m_masterPassword);

    // Agrupa usando a lógica do map
    std::map<std::string, int> contagem;
    for (const auto& e : entries) {
        contagem[e.platform]++;
    }

    for (const auto& par : contagem) {
        QString texto = QString::fromStdString(par.first) + " (" + QString::number(par.second) + ")";
        listaPlataformas->addItem(texto);
    }
}

void MainWindow::mostrarDetalhesConta(QListWidgetItem *item) {
    if (!item) return;

    // Descobre qual plataforma foi clicada (remove a contagem de contas do texto)
    std::string platSelecionada = item->text().toStdString();
    size_t pos = platSelecionada.find(" (");
    if (pos != std::string::npos) {
        platSelecionada = platSelecionada.substr(0, pos);
    }

    Storage storage("vault.json");
    auto entries = storage.loadVault(m_masterPassword);

    // CORREÇÃO: Blindagem do cabeçalho da plataforma
    QString textoDetalhes = "<h3>Contas em " + QString::fromStdString(platSelecionada).toHtmlEscaped() + ":</h3><br>";
    bool encontrou = false;

    for (const auto& e : entries) {
        if (e.platform == platSelecionada) {
            encontrou = true;

            // CORREÇÃO CRÍTICA: Convertendo e aplicando escape HTML para evitar cortes por caracteres como '_'
            QString user  = QString::fromStdString(e.username).toHtmlEscaped();
            QString pass  = QString::fromStdString(e.password).toHtmlEscaped();
            QString sec   = QString::fromStdString(e.secretKey).toHtmlEscaped();
            QString rec   = QString::fromStdString(e.recoveryEmail).toHtmlEscaped();
            QString phone = QString::fromStdString(e.phoneNumber).toHtmlEscaped();

            textoDetalhes += "<b>Usuário:</b> " + user + "<br>";
            textoDetalhes += "<b>Senha:</b> " + pass + "<br>";

            if (!e.secretKey.empty())
                textoDetalhes += "<b>Chave Secreta:</b> " + sec + "<br>";
            if (!e.recoveryEmail.empty())
                textoDetalhes += "<b>Recuperação:</b> " + rec + "<br>";
            if (!e.phoneNumber.empty())
                textoDetalhes += "<b>Telefone:</b> " + phone + "<br>";

            textoDetalhes += "<hr>";
        }
    }

    if (!encontrou) {
        textoDetalhes = "<i>Nenhum dado encontrado para esta plataforma.</i>";
    }

    detalhesLabel->setText(textoDetalhes);
}

void MainWindow::abrirFormularioCadastro() {
    CadastroDialog dialog(this);

    // Se o usuário preencheu tudo e clicou em "Salvar"
    if (dialog.exec() == QDialog::Accepted) {
        PasswordEntry newEntry = dialog.getEntry();

        // Validação simples de campos obrigatórios
        if (newEntry.platform.empty() || newEntry.username.empty() || newEntry.password.empty()) {
            QMessageBox::warning(this, "Erro", "Plataforma, Usuário e Senha são obrigatórios!");
            return;
        }

        Storage storage("vault.json");

        // Carrega as senhas atuais do cofre para adicionar a nova junto delas
        auto currentEntries = storage.loadVault(m_masterPassword);
        currentEntries.push_back(newEntry);

        // Reescreve o arquivo criptografado com a nova senha inclusa
        if (storage.saveVault(currentEntries, m_masterPassword)) {
            QMessageBox::information(this, "Sucesso", "Nova conta cadastrada com proteção!");
            carregarPlataformas(); // Atualiza a lista visual na tela principal na hora!
        } else {
            QMessageBox::critical(this, "Erro", "Não foi possível salvar os dados no arquivo.");
        }
    }
}