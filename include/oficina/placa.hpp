#pragma once
#include <string_view>

// Por que uma placa Mercosul (formato ABC1D23) pode ser recusada.
// E um enum class, e nao uma string, para que o switch de descrever()
// faca o compilador avisar quando um motivo novo aparecer sem tratamento.
enum class MotivoPlaca {
    Vazia,           // nada foi digitado
    TamanhoErrado,   // nao tem os 7 caracteres
    LetraEsperada,   // posicoes 1, 2, 3 e 5 tem de ser letras maiusculas
    DigitoEsperado,  // posicoes 4, 6 e 7 tem de ser digitos
};

// descreve o motivo em texto fixo: devolve literais, sem alocar
std::string_view descrever(MotivoPlaca motivo);
