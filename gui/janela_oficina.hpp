#pragma once
#include <QWidget>

// declaracoes antecipadas: o cabecalho so guarda ponteiros, entao nao
// precisa dos cabecalhos inteiros de cada widget
class QComboBox;
class QLabel;
class QLineEdit;
class QListWidget;
class QPushButton;

// A janela da oficina: o segundo front-end, montado em codigo.
// Ela e dona dos seus widgets pela arvore de objetos do Qt: cada um e
// criado com new, recebe a janela como pai (via layout) e e destruido
// junto com ela. Por isso nao ha delete em lugar nenhum.
class JanelaOficina : public QWidget {
    Q_OBJECT

public:
    explicit JanelaOficina(QWidget* pai = nullptr);

private slots:
    void receber();

private:
    QLineEdit* placa_;
    QComboBox* tipo_;
    QPushButton* botaoReceber_;
    QPushButton* botaoAtender_;
    QPushButton* botaoProcurar_;
    QListWidget* lista_;
    QLabel* status_;
};
