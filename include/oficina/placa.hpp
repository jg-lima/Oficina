#pragma once
#include <string>
#include <string_view>
#include <variant>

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

// O par de promessas: a MESMA validacao, duas assinaturas.

// promete RESPONDER se a placa serve: devolve a placa ou o motivo da recusa.
// Quem chama escolhe o caminho pelo motivo (pedir de novo, corrigir...).
std::variant<std::string, MotivoPlaca> interpretar_placa(const std::string& texto);

// promete DEVOLVER uma placa valida. Se nao pode cumprir, nao tem o que
// retornar: lanca PlacaInvalida (de oficina/erros.hpp) com o motivo dentro.
std::string exigir_placa(const std::string& texto);
