#pragma once

#include "oficina/contador_de_instancias.hpp"
#include "oficina/veiculo.hpp"
#include <string>

class Moto final : public Veiculo,
                   public contador_de_instancias<Moto> {
public:
    Moto(std::string placa, int cilindradas);
    ~Moto() override;

    std::string tipo() const override;
    std::string servicos() const override;
    int custoRevisao() const override;

private:
    int cilindradas_;
};
