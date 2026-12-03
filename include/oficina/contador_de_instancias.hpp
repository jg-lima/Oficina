#pragma once

// Contador de instancias por CRTP: cada classe concreta passa A SI MESMA
// como T (class Moto : ..., public contador_de_instancias<Moto>), e assim
// cada tipo ganha o seu proprio par de contadores estaticos.
// Escrever contador_de_instancias<Veiculo> em todas compilaria em silencio,
// mas todas dividiriam o mesmo contador.
template <typename T>
class contador_de_instancias {
public:
    inline static int vivos = 0;
    inline static int criados = 0;

protected:
    // protegidos e NAO virtuais: esta base nao existe para ser usada por
    // ponteiro, entao ninguem a destroi por ela e ela nao paga vtable
    contador_de_instancias() {
        ++vivos;
        ++criados;
    }

    // copiar e nascer: a copia tambem conta como uma instancia nova
    contador_de_instancias(const contador_de_instancias&) {
        ++vivos;
        ++criados;
    }

    contador_de_instancias& operator=(const contador_de_instancias&) = default;

    ~contador_de_instancias() { --vivos; }
};
