#include "oficina/contrato.hpp"  // R14: se uma afirmacao falhar, nao compila
#include "painel_terminal.hpp"

#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <variant>
#include <vector>

namespace {

int somaVivos() {
    return CarroCombustao::vivos + CarroEletrico::vivos + Moto::vivos;
}

int somaCriados() {
    return CarroCombustao::criados + CarroEletrico::criados + Moto::criados;
}

// O carregador da oficina so aceita quem cumpre o contrato Recarregavel:
// nao sabe (nem precisa saber) que tipo de veiculo esta ligado nele.
void ligarNoCarregador(const Recarregavel& r) {
    std::cout << "  carregador: bateria de " << r.capacidadeKwh() << "kWh, pronta em "
              << r.tempoRecargaMin() << " min\n";
}

// junta varias lambdas num so objeto, uma por alternativa do variant:
// se faltar uma, o std::visit nao compila
template <typename... Fs>
struct sobrecarga : Fs... {
    using Fs::operator()...;
};
template <typename... Fs>
sobrecarga(Fs...) -> sobrecarga<Fs...>;

}  // namespace

int main() {
    // ---------- 1. o acervo polimorfico (R10, R11) ----------
    {
        std::cout << "=== 1. o acervo polimorfico ===\n";
        std::vector<std::unique_ptr<Veiculo>> acervo;
        acervo.push_back(std::make_unique<CarroCombustao>("ABC1D23", 4));
        acervo.push_back(std::make_unique<CarroEletrico>("ELE2E45", 60));
        acervo.push_back(std::make_unique<Moto>("MOT3O67", 300));

        // percorrido por ponteiro base: cada veiculo responde pela sua virtual
        for (const auto& v : acervo) {
            std::cout << "  " << v->ordemDeServico() << '\n';
        }
    }  // o vector destroi os unique_ptr, que destroem os veiculos

    // ---------- 2. os operadores (R12) ----------
    {
        std::cout << "=== 2. os operadores ===\n";
        FilaDeServico fila;
        fila += std::make_unique<Moto>("MOT9Z99", 150);
        (fila += std::make_unique<CarroEletrico>("ELE8Y88", 40))
            += std::make_unique<CarroCombustao>("CMB7X77", 3);  // += devolve a propria fila

        std::cout << "  fila com " << fila.size() << " veiculos (entraram com +=)\n";
        for (const auto& v : fila) {
            std::cout << "  " << *v << '\n';  // operator<< livre
        }

        // o primeiro da fila sai para atendimento: a posse passa da fila para 'atendido'
        std::unique_ptr<Veiculo> atendido = fila.atenderProximo();
        std::cout << "  atendido: " << *atendido << '\n';
        std::cout << "  restam " << fila.size() << " veiculos na fila\n";
    }  // 'atendido' e a fila destroem os veiculos que ainda tem

    // ---------- 3. os contadores (R13) ----------
    std::cout << "=== 3. os contadores ===\n";
    {
        CarroCombustao carro("TST1A11", 4);
        CarroEletrico eletrico("TST2B22", 50);
        Moto moto("TST3C33", 125);
        ligarNoCarregador(eletrico);  // o eletrico usado pelo contrato, sem cast
        std::cout << "  dentro do escopo: 3 veiculos na pilha vivos=" << somaVivos()
                  << " criados=" << somaCriados() << '\n';
    }
    std::cout << "  depois do escopo: destrutores rodaram vivos=" << somaVivos() << '\n';

    // ---------- 4. os templates (T1, T3) ----------
    {
        std::cout << "=== 4. os templates ===\n";
        // FilaDeServico e FilaDeOrcamento sao FilaDe<unique_ptr<Veiculo>> e
        // FilaDe<string>: dois tipos distintos, sem parentesco nenhum
        FilaDeServico revisao;
        revisao += std::make_unique<CarroEletrico>("REV1A11", 75);
        revisao += std::make_unique<Moto>("REV2B22", 600);
        revisao += std::make_unique<Moto>("REV3C33", 160);
        std::cout << "  fila de revisao (" << revisao.size() << " veiculos):\n";
        revisao.listar(std::cout);

        FilaDeOrcamento orcamento;
        (orcamento += "ORC1C11") += "ORC2D22";
        orcamento += "ORC3E33";
        std::cout << "  fila de orcamento (" << orcamento.size() << " placas):\n";
        orcamento.listar(std::cout);
        std::cout << "  orcamento de " << orcamento.atenderProximo() << " feito, restam "
                  << orcamento.size() << " placas\n";

        // CRTP: cada tipo tem o seu contador. Agora ha 0 carros a combustao,
        // 1 eletrico e 2 motos vivos, e os numeros saem diferentes
        std::cout << "  contadores (CRTP, um por tipo):\n"
                  << "    CarroCombustao vivos=" << CarroCombustao::vivos
                  << " criados=" << CarroCombustao::criados << '\n'
                  << "    CarroEletrico  vivos=" << CarroEletrico::vivos
                  << " criados=" << CarroEletrico::criados << '\n'
                  << "    Moto           vivos=" << Moto::vivos
                  << " criados=" << Moto::criados << '\n';
    }

    // ---------- 5. os erros (E2, E3, E4) ----------
    {
        std::cout << "=== 5. os erros ===\n";

        // E3: variant -- quem chama recebe a placa ou o motivo e escolhe o caminho
        std::cout << "  interpretar_placa (variant):\n";
        for (const char* texto : {"BRA2E19", "", "BRA2E1", "bra2e19", "BRA2EI9"}) {
            std::cout << "    \"" << texto << "\" -> ";
            std::visit(sobrecarga{
                           [](const std::string& placa) {
                               std::cout << "aceita: " << placa << '\n';
                           },
                           [](MotivoPlaca motivo) {
                               std::cout << "recusada: " << descrever(motivo) << '\n';
                           },
                       },
                       interpretar_placa(texto));
        }

        // E2: optional -- procurar e nao achar e resposta, nao erro
        FilaDeServico fila;
        fila += std::make_unique<CarroCombustao>("FIL1A11", 4);
        std::cout << "  posicaoNaFila (optional):\n";
        for (const char* placa : {"FIL1A11", "SUM9Z99"}) {
            const std::optional<std::size_t> posicao = posicaoNaFila(fila, placa);
            std::cout << "    " << placa << " -> ";
            if (posicao) {
                std::cout << "posicao " << *posicao << " na fila\n";
            } else {
                std::cout << "nullopt (nao esta na fila)\n";
            }
        }
        try {
            std::cout << "    veiculoNaFila(\"SUM9Z99\") -> ";
            std::cout << veiculoNaFila(fila, "SUM9Z99") << '\n';
        } catch (const VeiculoIndisponivel& e) {
            std::cout << "lancou VeiculoIndisponivel: " << e.what() << " [placa=" << e.placa()
                      << "]\n";
        }

        // E4: o par de promessas, com a MESMA entrada ruim
        const std::string ruim = "BRA2EI9";
        std::cout << "  o par de promessas, mesma entrada \"" << ruim << "\":\n";
        const auto resposta = interpretar_placa(ruim);
        if (const MotivoPlaca* motivo = std::get_if<MotivoPlaca>(&resposta)) {
            std::cout << "    interpretar_placa responde: " << descrever(*motivo) << '\n';
        }
        try {
            const std::string placa = exigir_placa(ruim);
            std::cout << "    exigir_placa devolveu " << placa << '\n';
        } catch (const PlacaInvalida& e) {
            std::cout << "    exigir_placa lanca PlacaInvalida: " << e.what() << '\n';
        }
    }

    // ---------- 6. o balcao (o mesmo nucleo que a janela usa) ----------
    {
        std::cout << "=== 6. o balcao ===\n";
        PainelTerminal painel;  // o balcao so conhece o contrato Painel
        Balcao balcao(painel);
        balcao.receber("BAL1A11", TipoVeiculo::Eletrico);
        balcao.receber("bal2b22", TipoVeiculo::Moto);  // recusada: o painel mostra o motivo
        balcao.receber("BAL3C33", TipoVeiculo::Combustao);

        const std::unique_ptr<Veiculo> atendido = balcao.atenderProximo();
        if (atendido) {
            std::cout << "  atendido: " << *atendido << '\n';
        }

        std::cout << "  procurar(\"BAL3C33\") -> " << balcao.procurar("BAL3C33") << '\n';
        for (const char* texto : {"SUM9Z99", "BAL3C3"}) {
            try {
                std::cout << "  procurar(\"" << texto << "\") -> ";
                std::cout << balcao.procurar(texto) << '\n';
            } catch (const ErroOficina& e) {
                std::cout << "lancou: " << e.what() << '\n';
            }
        }
    }  // o balcao destroi a fila, que destroi os veiculos que sobraram

    std::cout << "vivos=" << somaVivos() << '\n';
}
