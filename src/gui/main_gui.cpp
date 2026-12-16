#include "gui/janela_acai.hpp"

#include <QApplication>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    gui::JanelaAcai janela;
    janela.show();

    return app.exec();
}
