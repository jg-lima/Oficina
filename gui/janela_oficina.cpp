#include "janela_oficina.hpp"

#include <QComboBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>

JanelaOficina::JanelaOficina(QWidget* pai)
    : QWidget(pai),
      placa_(new QLineEdit),
      tipo_(new QComboBox),
      botaoReceber_(new QPushButton("Receber")),
      botaoAtender_(new QPushButton("Atender próximo")),
      botaoProcurar_(new QPushButton("Procurar")),
      lista_(new QListWidget),
      status_(new QLabel("Digite a placa e escolha o tipo do veículo.")) {
    setWindowTitle("Oficina");

    placa_->setPlaceholderText("placa Mercosul, ex.: ABC1D23");
    tipo_->addItem("carro a combustão");
    tipo_->addItem("carro elétrico");
    tipo_->addItem("moto");

    // linha de cima: placa, tipo e o botao que recebe
    auto* entrada = new QHBoxLayout;
    entrada->addWidget(placa_, 1);  // o campo da placa e quem estica
    entrada->addWidget(tipo_);
    entrada->addWidget(botaoReceber_);

    // linha de baixo: as acoes sobre a fila
    auto* acoes = new QHBoxLayout;
    acoes->addWidget(botaoAtender_);
    acoes->addWidget(botaoProcurar_);
    acoes->addStretch();

    // o layout vertical tem a janela como pai e aninha os dois horizontais;
    // ao entrar num layout, cada widget passa a ter a janela como pai
    auto* principal = new QVBoxLayout(this);
    principal->addLayout(entrada);
    principal->addWidget(lista_, 1);  // a lista ocupa a sobra de altura
    principal->addLayout(acoes);
    principal->addWidget(status_);

    // o botao e o Enter no campo levam ao mesmo slot: nenhum dos dois
    // sabe que a janela existe, so emitem o sinal
    connect(botaoReceber_, &QPushButton::clicked, this, &JanelaOficina::receber);
    connect(placa_, &QLineEdit::returnPressed, this, &JanelaOficina::receber);
}

void JanelaOficina::receber() {
    const QString texto = placa_->text();
    if (texto.isEmpty()) {
        QMessageBox::warning(this, "Oficina", "Digite uma placa antes de receber o veículo.");
        return;
    }
    // provisorio: ainda sem o nucleo, a lista guarda o texto digitado
    lista_->addItem(texto + " — " + tipo_->currentText());
    status_->setText("Recebido: " + texto);
    placa_->clear();
}
