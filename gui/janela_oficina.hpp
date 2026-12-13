#pragma once
#include "oficina/balcao.hpp"
#include "oficina/painel.hpp"

#include <QWidget>

// declaracoes antecipadas: o cabecalho so guarda ponteiros, entao nao
// precisa dos cabecalhos inteiros de cada widget
class QComboBox;
class QLabel;
class QLineEdit;
class QListWidget;
class QPushButton;

// A janela da oficina: o segundo front-end, montado em codigo.
//
// Heranca multipla: e um QWidget (para ser janela) e cumpre o contrato
// Painel do nucleo (para mostrar o balcao), como o PainelTerminal cumpre
// a sua maneira. QWidget vem PRIMEIRO: o codigo que o moc gera presume que
// a primeira base e a que vem de QObject.
//
// Posse: a janela e dona dos widgets pela arvore de objetos do Qt (criados
// com new, com a janela como pai, destruidos junto com ela: sem delete).
// E dona do balcao por valor, e o balcao e dono da fila e dos veiculos.
// A lista so recebe texto: nenhum veiculo passa para o lado do Qt.
class JanelaOficina : public QWidget, public Painel {
    Q_OBJECT

public:
    explicit JanelaOficina(QWidget* pai = nullptr);

    // o contrato Painel, do jeito da janela
    void mostrarFila(const FilaDeServico& fila) override;
    void mostrarRecusa(MotivoPlaca motivo) override;

private slots:
    void receber();
    void atender();
    void procurar();

private:
    TipoVeiculo tipoEscolhido() const;

    QLineEdit* placa_;
    QComboBox* tipo_;
    QPushButton* botaoReceber_;
    QPushButton* botaoAtender_;
    QPushButton* botaoProcurar_;
    QListWidget* lista_;
    QLabel* status_;

    // por ultimo: o balcao recebe a janela como Painel, e tudo o que o
    // painel usa (lista_, status_) ja tem de existir quando ele nascer
    Balcao balcao_;
};
