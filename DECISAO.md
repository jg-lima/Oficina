# Decisões de projeto

## 1. Por que a base é abstrata?
Na oficina não faz sentido revisar um veículo sem especificar o tipo de veículo que será revisado, porque o que vai ser mexido e quanto vai custar só dá pra saber quando o veículo chega e você vê o que ele é, por exemplo: carro a combustão (óleo, filtro, velas), moto (corrente, pastilhas) ou carro elétrico (bateria). Por isso tipo(), servicos() e custoRevisao() ficam como virtuais puros em Veiculo. Se custoRevisao() tivesse uma implementação padrão tipo return 0;, alguém poderia criar um veículo novo, esquecer de implementar o método, o código compilaria de boa e a oficina soltaria ordem de serviço de graça sem ninguém notar. Deixando puro, se faltar implementação o compilador já barra na hora. O que Veiculo já deixa pronto é a moldura: ordemDeServico() não é virtual e mantém sempre o mesmo padrão visual e estrutural, puxando o conteúdo específico de cada tipo.

## 2. Por que cada herança é da forma que é?

Cada tipo de herança foi escolhido conforme o papel da classe no sistema. A herança pública em CarroCombustao, CarroEletrico e Moto a partir de Veiculo existe porque cada um deles é de fato um veículo da oficina, então precisa poder entrar em qualquer lugar que espere um Veiculo, seja no acervo, na fila ou na ordem de serviço. Já em CarroEletrico, a herança múltipla de Veiculo e Recarregavel faz sentido porque ele é um veículo e, além disso, cumpre o contrato de poder ir pra tomada ou ir pro carregador; ser recarregável não é a identidade base dele, mas uma capacidade que ele atende, e como Recarregavel não guarda estado nem dados, não gera conflito ou duplicação de atributos. Por fim, a herança privada de FilaDeServico a partir do deque de veículos acontece porque a fila apenas usa um deque por baixo dos panos, mas não é um deque. Escolhi o deque em vez do vector porque a fila sai pela frente, e o deque tira o primeiro sem empurrar todos os outros uma posição. Se alguém pudesse tratar a fila como um deque comum, conseguiria inserir itens no meio e bagunçar a ordem. Por isso só reexponho, com using, size e empty pra ver quantos estão esperando, e escrevo begin e end constantes pra percorrer a fila só olhando: com eles não dá pra trocar dois veículos de lugar nem tirar um do meio. Deixei de fora insert e emplace pra ninguém furar fila, erase, pop_back e pop_front pra ninguém sair sem ser atendido (a saída é só pelo atenderProximo), operator[] e at pra não mexer em item por índice solto, os begin e end não constantes pra ninguém reordenar a fila pelos iteradores e clear pra não limpar tudo de uma vez, restando apenas o += como entrada no final.

## 3. Quem é dono de quê?

Cada veículo criado com make_unique tem um único dono por vez, e isso está escrito no tipo do ponteiro que guarda o veículo, o ponteiro único unique_ptr: ele não pode ser copiado, só transferido de um dono para outro. No acervo da seção 1, quem manda no tempo de vida dos veículos é o vetor. Na seção 2, a responsabilidade passa para a FilaDeServico: o += recebe o ponteiro por valor, então quem coloca um veículo na fila entrega a posse para ela; e o += recusa um ponteiro nulo, lançando exceção, porque na fila só entra veículo de verdade. Quando um veículo é atendido, o atenderProximo() devolve o ponteiro, e a posse sai da fila e passa para quem chamou. Quando o vetor ou a fila saem de escopo, os unique_ptr são destruídos e acionam o destrutor virtual de Veiculo, limpando as classes derivadas corretamente. Na seção 3, os objetos ficam na pilha e o próprio escopo do bloco cuida de destruir tudo quando fecha. Com isso, não existe nenhum delete solto no código e o vivos=0 no final confirma que todos os destrutores rodaram como esperado.

## 4. Por que cada operador é membro ou livre?

A escolha entre operador livre ou membro depende diretamente de quem está à esquerda da operação. O operator<< precisa ser livre porque o operando da esquerda é a classe ostream, que não é uma classe minha, então não tenho como sair adicionando métodos dentro dela; ele apenas pega ordemDeServico(), envia para o stream e devolve o próprio ostream para permitir encadeamento. Já o operator+= é membro de FilaDeServico porque o alvo à esquerda é a própria fila, que tem seu estado alterado ao receber um veículo no final, e seguindo o padrão dos operadores de atribuição composta ele retorna FilaDeServico&, uma referência para a própria fila —, o que permite encadear (fila += a) += b da mesma forma que o += nativo da linguagem.

## Unidade III

### O que o compilador disse

As três quebras foram feitas de propósito, uma de cada vez: alterei o código, rodei `make`, copiei a resposta do terminal e desfiz a alteração antes da próxima. O que está no repositório é o código certo. Aqui fica o registro do que aconteceu quando ele foi quebrado. Dos blocos abaixo tirei só as linhas de contexto ("In file included from…" e o código sublinhado); as linhas que ficaram estão como o terminal mostrou.

#### Quebra 1: instanciar a fila com um T proibido

Escrevi `FilaDe<Veiculo*> quebra1;` no começo do `main`, ou seja, tentei criar uma fila de veículos guardados por ponteiro cru. O compilador parou na própria definição da `FilaDe`, no primeiro dos meus dois `static_assert`, o que proíbe ponteiro, e quem instanciou leu a frase que eu escrevi, e não dezenas de linhas de dentro da biblioteca:

```
/home/jgabriel/Oficina/include/oficina/fila_de.hpp: In instantiation of ‘class FilaDe<Veiculo*>’:
/home/jgabriel/Oficina/src/main.cpp:39:22:   required from here
/home/jgabriel/Oficina/include/oficina/fila_de.hpp:29:19: error: static assertion failed: FilaDe<T>: T nao pode ser ponteiro cru. A fila e dona do que guarda, e um ponteiro cru nao diz quem apaga o veiculo; use std::unique_ptr
/home/jgabriel/Oficina/include/oficina/fila_de.hpp:29:19: note: ‘!(bool)std::is_pointer_v<Veiculo*>’ evaluates to false
```

A nota da última linha mostra a condição avaliada com o meu T: `is_pointer_v<Veiculo*>` é verdadeiro, então a negação deu falso e a restrição barrou o uso. É exatamente o caso que essa restrição existe para impedir. Se a fila aceitasse `Veiculo*`, ninguém saberia quem deve apagar o veículo quando ele sai da fila, e o `vivos=0` deixaria de ser garantido.

#### Quebra 2: trocar os `if constexpr` de `FilaDe` por `if` comum

Troquei os dois `if constexpr` da `FilaDe` (o do `+=` e o do `listar()`) por `if` comum. Com `if constexpr`, o compilador descarta o ramo que não serve para o T de cada instanciação. Com `if` comum, ele compila os dois ramos para os dois T, e cada ramo quebra justamente no T que não é o dele. A saída inteira teve 407 linhas, a maior parte com a lista de candidatos do `operator<<`. Os erros foram quatro, dois para cada T.

Para `T = std::unique_ptr<Veiculo>`, a fila de revisão, quebraram os ramos escritos para valor:

```
/home/jgabriel/Oficina/include/oficina/fila_de.hpp: In instantiation of ‘FilaDe<T>& FilaDe<T>::operator+=(T) [with T = std::unique_ptr<Veiculo>]’:
/home/jgabriel/Oficina/include/oficina/fila_de.hpp:56:22: error: ‘class std::unique_ptr<Veiculo>’ has no member named ‘empty’
/home/jgabriel/Oficina/include/oficina/fila_de.hpp: In instantiation of ‘void FilaDe<T>::listar(std::ostream&) const [with T = std::unique_ptr<Veiculo>; std::ostream = std::basic_ostream<char>]’:
/home/jgabriel/Oficina/include/oficina/fila_de.hpp:85:20: error: no match for ‘operator<<’ (operand types are ‘std::ostream’ {aka ‘std::basic_ostream<char>’} and ‘const std::unique_ptr<Veiculo>’)
```

O primeiro erro é o `item.empty()` do `+=`, que é a forma de recusar uma placa vazia, mas um ponteiro não tem `empty`. O segundo é o `os << item` do `listar()`, que imprime uma placa direto, mas não existe `<<` para um `unique_ptr`. O veículo precisa ser impresso pelo que ele é, com `*item`.

Para `T = std::string`, a fila de orçamento, quebraram os ramos escritos para veículo:

```
/home/jgabriel/Oficina/include/oficina/fila_de.hpp: In instantiation of ‘FilaDe<T>& FilaDe<T>::operator+=(T) [with T = std::__cxx11::basic_string<char>]’:
/home/jgabriel/Oficina/include/oficina/fila_de.hpp:52:17: error: no match for ‘operator!’ (operand type is ‘std::__cxx11::basic_string<char>’)
/home/jgabriel/Oficina/include/oficina/fila_de.hpp: In instantiation of ‘void FilaDe<T>::listar(std::ostream&) const [with T = std::__cxx11::basic_string<char>; std::ostream = std::basic_ostream<char>]’:
/home/jgabriel/Oficina/include/oficina/fila_de.hpp:83:23: error: no match for ‘operator*’ (operand type is ‘const std::__cxx11::basic_string<char>’)
```

Aqui o `!item` do `+=`, que recusa um veículo nulo, não serve para string, porque string não converte para `bool`. E o `*item` do `listar()`, que chega ao veículo por trás do ponteiro, também não, porque string não tem `*`. Juntando os dois lados, cada um dos quatro ramos só compila para um dos dois tipos. Era isso que o requisito pedia: se a troca por `if` comum tivesse compilado, a decisão seria de execução escrita com sintaxe de compilação, e o `if constexpr` não estaria decidindo nada.

#### Quebra 3: um motivo novo no enum, sem tratá-lo no switch

Acrescentei o valor `PlacaAntiga` ao `enum class MotivoPlaca`, como se a oficina passasse a recusar placas no formato antigo, mas não escrevi o `case` dele no `switch` de `descrever()`. Como esse `switch` não tem `default:` de propósito, o compilador percebeu o valor sem tratamento, e o `-Werror` da biblioteca transformou o aviso em erro:

```
/home/jgabriel/Oficina/src/placa.cpp: In function ‘std::string_view descrever(MotivoPlaca)’:
/home/jgabriel/Oficina/src/placa.cpp:17:12: error: enumeration value ‘PlacaAntiga’ not handled in switch [-Werror=switch]
cc1plus: all warnings being treated as errors
```

O nome entre colchetes, `-Werror=switch`, é o aviso `-Wswitch` (que vem no `-Wall`) promovido a erro. Esse aviso é o argumento inteiro para o motivo ser um `enum class` e não uma `std::string`. Com string, o motivo novo passaria sem aviso nenhum, e a placa antiga seria recusada com a descrição "?", sem ninguém perceber. Com o enum, o projeto não compila enquanto alguém não decidir o que dizer sobre o motivo novo.

## Uso de assistentes de IA

Usei três inteligências artificiais:

Claude (Anthropic): montou o roteiro do trabalho a partir do enunciado, revisou cada arquivo que eu escrevi compilando sob o portão de avisos e explicou os erros do compilador. Também escreveu partes do código e o README.

Gemini (Google): usei para revisar alguns arquivos e tirar dúvidas quando o limite de uso do Claude acabou.

Devin (Cognition AI): ganhei acesso gratuito num hackathon de que participei e quis testá-lo fora do hackathon. Usei para validar o código contra os requisitos do enunciado (rodando make limpa e make verifica) e corrigir erros. Ele mostrou que a fila deixava trocar e tirar veículos do meio pelos iteradores, o que contradizia a minha resposta 2; a correção foi trocar os begin e end reexpostos por versões constantes. Também troquei o vector da fila por um deque, fiz o += recusar ponteiro nulo e fiz a revisão da moto usar as cilindradas.

O que as IAs apontaram e eu aproveitei:

Claude: na revisão ele apontou que a interface Recarregavel nunca era usada como contrato e que a fila não tinha como atender ninguém, o que contradizia a minha resposta 2. Daí vieram o ligarNoCarregador no main e o atenderProximo na fila.

O que as IAs erraram:

Gemini: sugeriu colocar override em ordemDeServico(). Isso está errado, porque essa função é a moldura do R11: ela não é virtual de propósito e nenhuma derivada deve reescrevê-la. Com override, o código nem compilaria, já que não existe função virtual para sobrescrever.

Claude: sugeriu provar que a base não é copiável só com !std::is_copy_constructible_v<Veiculo>. Essa afirmação passa sempre, porque uma classe abstrata nunca pode ser construída, com ou sem = delete. Descobri isso apagando o construtor e vendo que a afirmação continuava passando. A correção foi afirmar também que nenhuma das classes concretas é copiável: se a base deixasse copiar, elas herdariam a cópia.
