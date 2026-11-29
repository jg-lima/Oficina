#pragma once
#include "oficina/veiculo.hpp"
#include <deque>
#include <memory>
#include <stdexcept>
#include <utility>

// A fila da oficina e FEITA DE um deque, mas nao E um deque:
// so se entra pelo fim (+=) e so se sai pela frente (atenderProximo).
class FilaDeServico : private std::deque<std::unique_ptr<Veiculo>> {
    using Base = std::deque<std::unique_ptr<Veiculo>>;

public:
    using Base::const_iterator;
    using Base::size;
    using Base::empty;

    // percorrer a fila so para olhar: iteradores constantes nao deixam
    // trocar a ordem nem tirar um veiculo do meio
    const_iterator begin() const { return Base::cbegin(); }
    const_iterator end() const { return Base::cend(); }

    // entra no fim da fila; a fila passa a ser a dona do veiculo
    FilaDeServico& operator+=(std::unique_ptr<Veiculo> v) {
        if (!v) {
            throw std::invalid_argument("FilaDeServico: nao entra na fila um veiculo nulo");
        }
        push_back(std::move(v));
        return *this;
    }

    // tira o primeiro da fila para atendimento e entrega a posse a quem chamou;
    // com a fila vazia, devolve um ponteiro nulo
    std::unique_ptr<Veiculo> atenderProximo() {
        if (empty()) {
            return nullptr;
        }
        std::unique_ptr<Veiculo> proximo = std::move(front());
        pop_front();
        return proximo;
    }
};
