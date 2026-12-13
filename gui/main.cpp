#include "janela_oficina.hpp"

#include <QApplication>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    JanelaOficina janela;
    janela.resize(720, 440);
    janela.show();
    return app.exec();
}
