#pragma once
#include "oficina/fila_de_servico.hpp"
#include "oficina/placa.hpp"

// Contrato "quem mostra o estado do balcao". O balcao avisa o painel do que
// aconteceu sem saber quem esta do outro lado: o terminal imprime, a janela
// preenche a lista e o status. Nada de apresentacao entra aqui.
class Painel {
public:
    virtual ~Painel() = default;

    // a fila mudou: mostre-a inteira, na ordem de atendimento
    virtual void mostrarFila(const FilaDeServico& fila) = 0;

    // uma placa foi recusada: mostre o motivo
    virtual void mostrarRecusa(MotivoPlaca motivo) = 0;
};
