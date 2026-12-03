#pragma once
#include "oficina/fila_de.hpp"
#include "oficina/veiculo.hpp"
#include <memory>
#include <string>

// os apelidos mantem o caso comum curto
using FilaDeServico = FilaDe<std::unique_ptr<Veiculo>>;  // veiculos esperando revisao
using FilaDeOrcamento = FilaDe<std::string>;             // placas esperando orcamento
