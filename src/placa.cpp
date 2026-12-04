#include "oficina/placa.hpp"

#include "oficina/erros.hpp"

#include <cstddef>
#include <utility>

namespace {

bool eLetraMaiuscula(char c) { return c >= 'A' && c <= 'Z'; }
bool eDigito(char c) { return c >= '0' && c <= '9'; }

}  // namespace

// sem default de proposito: um motivo novo sem case vira aviso [-Wswitch]
std::string_view descrever(MotivoPlaca motivo) {
    switch (motivo) {
        case MotivoPlaca::Vazia:
            return "a placa esta vazia";
        case MotivoPlaca::TamanhoErrado:
            return "a placa precisa ter 7 caracteres";
        case MotivoPlaca::LetraEsperada:
            return "esperava uma letra maiuscula (posicoes 1, 2, 3 e 5)";
        case MotivoPlaca::DigitoEsperado:
            return "esperava um digito (posicoes 4, 6 e 7)";
    }
    return "?";  // so para o compilador: todo valor ja retornou acima
}

// Placa Mercosul: ABC1D23 -> letra, letra, letra, digito, letra, digito, digito
std::variant<std::string, MotivoPlaca> interpretar_placa(const std::string& texto) {
    if (texto.empty()) {
        return MotivoPlaca::Vazia;
    }
    if (texto.size() != 7) {
        return MotivoPlaca::TamanhoErrado;
    }
    for (std::size_t i = 0; i < texto.size(); ++i) {
        const bool querDigito = (i == 3 || i == 5 || i == 6);
        if (querDigito && !eDigito(texto[i])) {
            return MotivoPlaca::DigitoEsperado;
        }
        if (!querDigito && !eLetraMaiuscula(texto[i])) {
            return MotivoPlaca::LetraEsperada;
        }
    }
    return texto;
}

// reaproveita interpretar_placa: valida uma vez so e converte a recusa em excecao
std::string exigir_placa(const std::string& texto) {
    auto resposta = interpretar_placa(texto);
    if (const MotivoPlaca* motivo = std::get_if<MotivoPlaca>(&resposta)) {
        throw PlacaInvalida(texto, *motivo);
    }
    return std::get<std::string>(std::move(resposta));
}
