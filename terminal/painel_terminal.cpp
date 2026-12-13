#include "painel_terminal.hpp"

#include <iostream>

void PainelTerminal::mostrarFila(const FilaDeServico& fila) {
    if (fila.empty()) {
        std::cout << "  fila vazia\n";
        return;
    }
    std::cout << "  fila (" << fila.size() << " veiculos):\n";
    fila.listar(std::cout);
}

// o texto vem do descrever() do nucleo: o mesmo que a janela mostra
void PainelTerminal::mostrarRecusa(MotivoPlaca motivo) {
    std::cout << "  recusada: " << descrever(motivo) << '\n';
}
