#include "oficina/balcao.hpp"

#include "oficina/carro_combustao.hpp"
#include "oficina/carro_eletrico.hpp"
#include "oficina/moto.hpp"
#include "oficina/placa.hpp"

#include <utility>
#include <variant>

// sem default de proposito: um tipo novo sem case vira aviso [-Wswitch]
std::unique_ptr<Veiculo> criarVeiculo(TipoVeiculo tipo, std::string placa) {
    switch (tipo) {
        case TipoVeiculo::Combustao:
            return std::make_unique<CarroCombustao>(std::move(placa), 4);  // 4 L de oleo
        case TipoVeiculo::Eletrico:
            return std::make_unique<CarroEletrico>(std::move(placa), 60);  // 60 kWh
        case TipoVeiculo::Moto:
            return std::make_unique<Moto>(std::move(placa), 160);          // 160 cc
    }
    return nullptr;  // so para o compilador: todo valor ja retornou acima
}

Balcao::Balcao(Painel& painel) : painel_(painel) {}

bool Balcao::receber(const std::string& texto, TipoVeiculo tipo) {
    auto resposta = interpretar_placa(texto);
    if (const MotivoPlaca* motivo = std::get_if<MotivoPlaca>(&resposta)) {
        painel_.mostrarRecusa(*motivo);
        return false;
    }
    fila_ += criarVeiculo(tipo, std::get<std::string>(std::move(resposta)));
    painel_.mostrarFila(fila_);
    return true;
}

std::unique_ptr<Veiculo> Balcao::atenderProximo() {
    std::unique_ptr<Veiculo> atendido = fila_.atenderProximo();
    painel_.mostrarFila(fila_);
    return atendido;
}

// reaproveita as duas promessas do nucleo: exigir_placa lanca se o texto
// nao e placa, veiculoNaFila lanca se a placa nao esta na fila
const Veiculo& Balcao::procurar(const std::string& texto) const {
    return veiculoNaFila(fila_, exigir_placa(texto));
}
