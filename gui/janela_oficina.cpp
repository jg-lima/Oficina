#include "janela_oficina.hpp"

#include "oficina/erros.hpp"
#include "oficina/fila_de_servico.hpp"
#include "oficina/placa.hpp"

#include <QComboBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>

#include <memory>
#include <optional>
#include <string>
#include <string_view>

namespace {

// A fronteira: o nucleo fala std::string, o Qt fala QString. A conversao
// acontece aqui, e em lugar nenhum antes.
QString paraQt(const std::string& texto) { return QString::fromStdString(texto); }

QString paraQt(std::string_view texto) {
    return QString::fromUtf8(texto.data(), static_cast<qsizetype>(texto.size()));
}

}  // namespace

JanelaOficina::JanelaOficina(QWidget* pai)
    : QWidget(pai),
      placa_(new QLineEdit),
      tipo_(new QComboBox),
      botaoReceber_(new QPushButton("Receber")),
      botaoAtender_(new QPushButton("Atender próximo")),
      botaoProcurar_(new QPushButton("Procurar")),
      lista_(new QListWidget),
      status_(new QLabel("Digite a placa e escolha o tipo do veículo.")),
      balcao_(*this) {  // o balcao so conhece a janela como Painel
    setWindowTitle("Oficina");

    placa_->setPlaceholderText("placa Mercosul, ex.: ABC1D23");
    // cada item do combo carrega o TipoVeiculo do nucleo como dado
    tipo_->addItem("carro a combustão", static_cast<int>(TipoVeiculo::Combustao));
    tipo_->addItem("carro elétrico", static_cast<int>(TipoVeiculo::Eletrico));
    tipo_->addItem("moto", static_cast<int>(TipoVeiculo::Moto));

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

    // nenhum botao sabe que a janela existe: so emitem o sinal
    connect(botaoReceber_, &QPushButton::clicked, this, &JanelaOficina::receber);
    connect(placa_, &QLineEdit::returnPressed, this, &JanelaOficina::receber);
    connect(botaoAtender_, &QPushButton::clicked, this, &JanelaOficina::atender);
    connect(botaoProcurar_, &QPushButton::clicked, this, &JanelaOficina::procurar);
}

// C1: a lista e um reflexo da fila do nucleo, refeita a cada mudanca.
// Ela nao guarda veiculos, so o texto de cada ordem de servico.
void JanelaOficina::mostrarFila(const FilaDeServico& fila) {
    lista_->clear();
    int posicao = 1;
    for (const auto& veiculo : fila) {
        lista_->addItem(QString::number(posicao++) + ". " + paraQt(veiculo->ordemDeServico()));
    }
}

// C2: o texto do motivo vem do descrever() do nucleo, o mesmo que o
// terminal imprime. Nenhum switch sobre MotivoPlaca aqui.
void JanelaOficina::mostrarRecusa(MotivoPlaca motivo) {
    status_->setText("Placa recusada: " + paraQt(descrever(motivo)));
}

TipoVeiculo JanelaOficina::tipoEscolhido() const {
    return static_cast<TipoVeiculo>(tipo_->currentData().toInt());
}

// a placa recusada nao chega aqui como erro: o balcao responde pelo
// variant e ja chamou mostrarRecusa
void JanelaOficina::receber() {
    const QString texto = placa_->text();
    if (balcao_.receber(texto.toStdString(), tipoEscolhido())) {
        status_->setText("Recebido: " + texto + " (" + tipo_->currentText() + ")");
        placa_->clear();
    } else {
        placa_->selectAll();
    }
    placa_->setFocus();
}

void JanelaOficina::atender() {
    // a posse do veiculo sai da fila e vem para ca; no fim do slot,
    // o unique_ptr destroi o veiculo atendido
    const std::unique_ptr<Veiculo> atendido = balcao_.atenderProximo();
    if (!atendido) {
        status_->setText("A fila está vazia: não há quem atender.");
        return;
    }
    status_->setText("Atendido: " + paraQt(atendido->ordemDeServico()));
}

// C3: procurar promete DEVOLVER o veiculo; quando nao pode, lanca, e cada
// excecao da hierarquia vira um dialogo. Nenhuma escapa do slot.
void JanelaOficina::procurar() {
    try {
        const Veiculo& veiculo = balcao_.procurar(placa_->text().toStdString());
        const std::optional<std::size_t> posicao = posicaoNaFila(balcao_.fila(), veiculo.placa());
        status_->setText("Na fila, posição " + QString::number(posicao.value_or(0)) + ": " +
                         paraQt(veiculo.ordemDeServico()));
    } catch (const PlacaInvalida& e) {
        // o what() ja traz o motivo em texto (montado com descrever no nucleo)
        QMessageBox::warning(this, "Placa inválida",
                             QString::fromUtf8(e.what()) +
                                 "\n\nFormato Mercosul: ABC1D23 (três letras, dígito, letra, "
                                 "dois dígitos).");
        placa_->selectAll();
        placa_->setFocus();
    } catch (const VeiculoIndisponivel& e) {
        // a placa guardada na excecao identifica quem faltou
        QMessageBox::information(this, "Veículo indisponível",
                                 QString::fromUtf8(e.what()) + "\n\nO veículo " +
                                     QString::fromUtf8(e.placa()) +
                                     " já foi atendido ou ainda não foi recebido.");
    } catch (const ErroOficina& e) {
        QMessageBox::critical(this, "Erro na oficina", QString::fromUtf8(e.what()));
    }
}
