#pragma once

#include "oficina/recarregavel.hpp"
#include "oficina/contador_de_instancias.hpp"
#include "oficina/veiculo.hpp"
#include <string>

class CarroEletrico final : public Veiculo, public Recarregavel,
                      public contador_de_instancias<CarroEletrico> {
public:
    CarroEletrico(std::string placa, int kwh);
    ~CarroEletrico() override;

    std::string tipo() const override;
    std::string servicos() const override;
    int custoRevisao() const override;

    int tempoRecargaMin() const override;
    int capacidadeKwh() const override;

private:
    int kwh_;
};
