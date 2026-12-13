#pragma once
#include "oficina/fila_de_servico.hpp"
#include "oficina/painel.hpp"
#include "oficina/veiculo.hpp"

#include <memory>
#include <string>

// Os tipos de veiculo que o balcao sabe receber.
enum class TipoVeiculo {
    Combustao,
    Eletrico,
    Moto,
};

// Cria o veiculo do tipo pedido, com a placa ja validada. O balcao nao
// pergunta litros, kWh nem cilindradas: usa o valor tipico de cada tipo,
// e essa escolha e da oficina, nao de quem apresenta.
std::unique_ptr<Veiculo> criarVeiculo(TipoVeiculo tipo, std::string placa);

// O balcao da oficina: recebe os veiculos, e dono da fila de servico e
// avisa o painel a cada mudanca. Antes isso estava escrito a mao no main;
// agora o terminal e a janela usam a mesma sequencia.
class Balcao {
public:
    explicit Balcao(Painel& painel);
    Balcao(const Balcao&) = delete;
    Balcao& operator=(const Balcao&) = delete;

    // interpreta a placa: se serve, cria o veiculo, poe na fila e mostra a
    // fila; se nao serve, mostra o motivo. Devolve se o veiculo entrou.
    bool receber(const std::string& texto, TipoVeiculo tipo);

    // tira o primeiro da fila e entrega a posse a quem chamou (nullptr se
    // a fila esta vazia), e mostra a fila que sobrou
    std::unique_ptr<Veiculo> atenderProximo();

    // promete DEVOLVER o veiculo de placa X: lanca PlacaInvalida se o texto
    // nao e placa, VeiculoIndisponivel se a placa nao esta na fila
    const Veiculo& procurar(const std::string& texto) const;

    const FilaDeServico& fila() const noexcept { return fila_; }

private:
    Painel& painel_;
    FilaDeServico fila_;
};
