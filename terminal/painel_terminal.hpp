#pragma once
#include "oficina/painel.hpp"

// O painel do terminal: mostra o estado do balcao em std::cout.
class PainelTerminal final : public Painel {
public:
    void mostrarFila(const FilaDeServico& fila) override;
    void mostrarRecusa(MotivoPlaca motivo) override;
};
