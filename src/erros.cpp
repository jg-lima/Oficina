#include "oficina/erros.hpp"

#include <algorithm>
#include <cstddef>

PlacaInvalida::PlacaInvalida(const std::string& placa, MotivoPlaca motivo)
    : ErroOficina("placa \"" + placa + "\" recusada: " + std::string(descrever(motivo))),
      motivo_(motivo) {}

VeiculoIndisponivel::VeiculoIndisponivel(const std::string& placa)
    : ErroOficina("veiculo de placa \"" + placa + "\" nao esta na oficina") {
    // guarda no maximo 7 caracteres; o ultimo char do vetor fica '\0'
    const std::size_t n = std::min(placa.size(), placa_.size() - 1);
    std::copy_n(placa.begin(), n, placa_.begin());
}
