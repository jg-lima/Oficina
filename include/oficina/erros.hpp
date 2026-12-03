#pragma once
#include "oficina/placa.hpp"

#include <array>
#include <stdexcept>
#include <string>

// Raiz dos erros da oficina. Deriva de std::runtime_error, e nao de
// std::exception direto, porque runtime_error ja guarda a mensagem e
// implementa what(): nao ha motivo para reescrever isso.
//
// Nenhuma excecao daqui tem membro std::string. A mensagem montada vai para
// o construtor da base, que ja a guarda. Copiar std::string aloca e pode
// lancar, e uma copia que lanca durante o desenrolar da pilha encerra o
// programa. O que fica ao lado e so dado estruturado, de copia sem risco.
class ErroOficina : public std::runtime_error {
public:
    explicit ErroOficina(const std::string& mensagem) : std::runtime_error(mensagem) {}
};

// CONTEUDO: a placa existe, mas nao serve.
// Guarda o motivo, para quem trata decidir pelo enum, sem reanalisar o texto.
class PlacaInvalida final : public ErroOficina {
public:
    PlacaInvalida(const std::string& placa, MotivoPlaca motivo);
    MotivoPlaca motivo() const noexcept { return motivo_; }

private:
    MotivoPlaca motivo_;
};

// ACESSO: o veiculo procurado nao esta ao alcance da oficina.
// Guarda a placa num vetor fixo de char (7 caracteres + '\0'): e o
// identificador que quem trata consulta, e copia-lo nao aloca.
class VeiculoIndisponivel final : public ErroOficina {
public:
    explicit VeiculoIndisponivel(const std::string& placa);
    const char* placa() const noexcept { return placa_.data(); }

private:
    std::array<char, 8> placa_{};
};
