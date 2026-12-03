#include "oficina/placa.hpp"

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
