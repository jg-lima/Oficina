#include "oficina/fila_de_servico.hpp"

#include "oficina/erros.hpp"

#include <cstddef>
#include <iterator>

std::optional<std::size_t> posicaoNaFila(const FilaDeServico& fila, const std::string& placa) {
    std::size_t posicao = 1;
    for (const auto& veiculo : fila) {
        if (veiculo->placa() == placa) {
            return posicao;
        }
        ++posicao;
    }
    return std::nullopt;
}

// reaproveita posicaoNaFila: procura uma vez so e converte a ausencia em excecao
const Veiculo& veiculoNaFila(const FilaDeServico& fila, const std::string& placa) {
    const std::optional<std::size_t> posicao = posicaoNaFila(fila, placa);
    if (!posicao) {
        throw VeiculoIndisponivel(placa);
    }
    auto it = fila.begin();
    std::advance(it, static_cast<std::ptrdiff_t>(*posicao - 1));
    return **it;
}
