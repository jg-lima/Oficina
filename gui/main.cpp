#include <QApplication>
#include <QWidget>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    QWidget janela;
    janela.setWindowTitle("Oficina");
    janela.show();
    return app.exec();
}
