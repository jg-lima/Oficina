#pragma once
#include "oficina/fila_de.hpp"
#include "oficina/veiculo.hpp"
#include <cstddef>
#include <memory>
#include <optional>
#include <string>

// os apelidos mantem o caso comum curto
using FilaDeServico = FilaDe<std::unique_ptr<Veiculo>>;  // veiculos esperando revisao
using FilaDeOrcamento = FilaDe<std::string>;             // placas esperando orcamento

// "Em que posicao da fila esta o veiculo de placa X?" (1 = o proximo a ser atendido).
// Se ele nao esta na fila, isso e uma resposta, nao um erro: std::nullopt.
// Quem pergunta (o balcao atendendo um cliente) segue sem o valor.
std::optional<std::size_t> posicaoNaFila(const FilaDeServico& fila, const std::string& placa);

// Promete DEVOLVER o veiculo de placa X que esta na fila. Quem chama vai
// trabalhar nele; se ele nao esta la, nao ha o que devolver: lanca
// VeiculoIndisponivel (de oficina/erros.hpp) com a placa dentro.
const Veiculo& veiculoNaFila(const FilaDeServico& fila, const std::string& placa);
