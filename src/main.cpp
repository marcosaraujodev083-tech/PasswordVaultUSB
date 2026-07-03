#include <QApplication>
#include "LoginWindow.h"

int main(int argc, char *argv[]) {
    // Inicializa o motor gráfico do Qt
    QApplication app(argc, argv);

    // Cria e exibe a nossa janela de login
    LoginWindow loginWindow;
    loginWindow.show();

    // Mantém o aplicativo rodando em loop até que a janela seja fechada
    return app.exec();
}