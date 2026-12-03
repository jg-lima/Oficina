#pragma once
#include "oficina/contador_de_instancias.hpp"
#include "oficina/veiculo.hpp"
#include <string>

class CarroCombustao final : public Veiculo,
                             public contador_de_instancias<CarroCombustao> {
public:
    CarroCombustao(std::string placa, int litrosOleo);
    ~CarroCombustao() override;

    std::string tipo() const override;
    std::string servicos() const override;
    int custoRevisao() const override;

private:
    int litrosOleo_;
};
