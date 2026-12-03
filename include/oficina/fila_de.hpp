#pragma once
#include <deque>
#include <memory>
#include <ostream>
#include <stdexcept>
#include <type_traits>
#include <utility>

// e_unique_ptr<T>: verdadeiro so quando T e um std::unique_ptr.
// Usado pelo if constexpr para separar "fila de veiculos" (a fila e dona
// de cada veiculo por unique_ptr) de "fila de valores" (placas, por exemplo).
template <typename T>
struct e_unique_ptr : std::false_type {};

template <typename U, typename D>
struct e_unique_ptr<std::unique_ptr<U, D>> : std::true_type {};

template <typename T>
inline constexpr bool e_unique_ptr_v = e_unique_ptr<T>::value;

// A fila da oficina e FEITA DE um deque, mas nao E um deque:
// so se entra pelo fim (+=) e so se sai pela frente (atenderProximo).
// Antes servia so para veiculos; agora qualquer coisa que espere a sua vez
// na oficina usa a mesma fila, sem escrever outra.
template <typename T>
class FilaDe : private std::deque<T> {
    using Base = std::deque<T>;

    static_assert(!std::is_pointer_v<T>,
                  "FilaDe<T>: T nao pode ser ponteiro cru. A fila e dona do que guarda, "
                  "e um ponteiro cru nao diz quem apaga o veiculo; use std::unique_ptr");
    static_assert(std::is_default_constructible_v<T>,
                  "FilaDe<T>: T precisa ter um valor vazio (construtor padrao). E com ele "
                  "que a fila vazia responde a atenderProximo()");

public:
    // const_iterator depende de T: num template, o nome precisa de typename
    using const_iterator = typename Base::const_iterator;
    using Base::size;
    using Base::empty;

    // percorrer a fila so para olhar: iteradores constantes nao deixam
    // trocar a ordem nem tirar um item do meio
    const_iterator begin() const { return Base::cbegin(); }
    const_iterator end() const { return Base::cend(); }

    // entra no fim da fila; a fila passa a ser a dona do item.
    // O que conta como "item invalido" depende do T, e isso e decidido
    // em tempo de compilacao: cada ramo so compila para o seu tipo.
    FilaDe& operator+=(T item) {
        if constexpr (e_unique_ptr_v<T>) {
            if (!item) {
                throw std::invalid_argument("FilaDe: nao entra na fila um veiculo nulo");
            }
        } else {
            if (item.empty()) {
                throw std::invalid_argument("FilaDe: nao entra na fila um item vazio");
            }
        }
        this->push_back(std::move(item));
        return *this;
    }

    // tira o primeiro da fila e entrega a posse a quem chamou;
    // com a fila vazia, devolve o valor vazio de T (nullptr, para veiculos)
    T atenderProximo() {
        if (empty()) {
            return T{};
        }
        T proximo = std::move(this->front());
        this->pop_front();
        return proximo;
    }

    // escreve a fila inteira, um item por linha, na ordem de atendimento.
    // Veiculo e impresso pelo que ele e (*item, o operator<< de Veiculo);
    // valor e impresso direto
    void listar(std::ostream& os) const {
        int posicao = 1;
        for (const T& item : *this) {
            os << "  " << posicao++ << ". ";
            if constexpr (e_unique_ptr_v<T>) {
                os << *item;
            } else {
                os << item;
            }
            os << '\n';
        }
    }
};
