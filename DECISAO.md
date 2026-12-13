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

### 5. Por que a sua classe virou um template?

Porque a oficina passou a ter uma segunda fila, a das placas de clientes que ligaram pedindo orçamento e ainda não trouxeram o carro, e ela funciona exatamente como a fila de revisão: entra pelo fim, sai pela frente, ninguém fura fila nem sai do meio. Sem o template, a `FilaDeOrcamento` seria uma cópia da `FilaDeServico` trocando só `unique_ptr<Veiculo>` por `string`, com o mesmo `+=`, o mesmo `atenderProximo()` e as mesmas restrições de acesso escritas de novo; e uma terceira fila (de peças esperando chegar, por exemplo) seria a terceira cópia. Com `FilaDe<T>`, as regras da fila moram num lugar só. O mesmo vale para o contador de instâncias: ele estava escrito três vezes, uma em cada veículo, e um caminhão na oficina seria a quarta cópia; com o CRTP, cada veículo só declara `contador_de_instancias<ele_mesmo>` e ganha o seu.

### 6. Qual a razão de domínio de cada restrição?

`!std::is_pointer_v<T>`: a fila é dona do que guarda. Se alguém criasse uma `FilaDe<Veiculo*>`, o veículo atendido sairia da fila como um ponteiro cru sem dono declarado, e ninguém saberia se quem o recebeu deve apagá-lo; o resultado seria um veículo nunca destruído (o `vivos=0` falharia) ou destruído duas vezes.

`std::is_default_constructible_v<T>`: quando não há ninguém esperando, `atenderProximo()` responde com o valor vazio do tipo, que é `nullptr` para a fila de revisão e uma placa vazia para a de orçamento. Um tipo sem valor vazio deixaria a fila sem ter o que responder ao mecânico que chama o próximo com a fila vazia.

### 7. Por que cada operação de erro tem a forma que tem?

`posicaoNaFila` devolve `std::optional` porque quem pergunta é o balcão atendendo um cliente que quer saber onde está o carro dele. Se o carro não está na fila, isso é uma resposta, não um erro: o balcão segue em frente sem o valor e avisa o cliente.

`interpretar_placa` devolve `std::variant<std::string, MotivoPlaca>` porque quem digitou a placa precisa do motivo para escolher o que fazer: se ela veio vazia, pede de novo; se tem tamanho errado, provavelmente faltou um caractere; se veio com letra no lugar de dígito, provavelmente trocou `I` por `1`. Só "não serve" não bastaria.

`exigir_placa` e `veiculoNaFila` lançam exceção porque a assinatura delas promete devolver uma placa válida ou o veículo para alguém trabalhar nele. Se não podem cumprir, não há o que retornar nem caminho a escolher ali: a falha sobe até quem pode tratá-la. Por isso a mesma placa ruim produz um motivo numa função e uma exceção na outra, e a mesma placa ausente produz `nullopt` numa e exceção na outra. A forma do erro segue a promessa da assinatura.

### 8. Por que a base do CRTP não é virtual, e por que o construtor é protegido?

Porque `contador_de_instancias` não é uma interface nem uma base polimórfica: ninguém guarda um `contador_de_instancias<Moto>*` nem destrói um veículo por ele. O veículo é destruído pelo ponteiro de `Veiculo`, que já tem destrutor virtual. Além disso, cada veículo tem uma base diferente (`contador_de_instancias<Moto>` e `contador_de_instancias<CarroEletrico>` não têm parentesco), então nem existe um ponteiro comum pelo qual chamar algo virtual. Um destrutor virtual aqui só faria cada veículo pagar um ponteiro de tabela virtual a mais e chamadas indiretas, sem nenhum uso. O construtor e o destrutor são protegidos para que o contador só exista como parte de um veículo: ninguém cria um contador solto, que contaria um veículo que não existe, e ninguém consegue apagar um veículo por um ponteiro do contador, que é justamente o caso em que um destrutor não virtual seria perigoso.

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

## Unidade III — o segundo front-end

### O que o compilador disse (Qt)

Fiz as três quebras do mesmo jeito das anteriores: uma de cada vez, alterando o código, rodando `make limpa && make`, copiando a resposta do terminal e desfazendo a alteração antes da próxima, até o projeto voltar a construir. Nada disso foi para o repositório. Dos blocos abaixo tirei só as linhas de contexto ("In file included from…" e o código sublinhado).

#### Quebra 1: sem AUTOMOC

Comentei `set(CMAKE_AUTOMOC ON)` no `CMakeLists.txt`. Todos os arquivos compilaram, inclusive `gui/main.cpp` e `gui/janela_oficina.cpp`; o erro só apareceu depois de `[100%] Linking CXX executable oficina_gui`, ou seja, na **ligação**, e não na compilação:

```
/usr/bin/ld: CMakeFiles/oficina_gui.dir/gui/main.cpp.o: in function `JanelaOficina::~JanelaOficina()':
main.cpp:(.text._ZN13JanelaOficinaD2Ev[_ZN13JanelaOficinaD5Ev]+0x13): undefined reference to `vtable for JanelaOficina'
/usr/bin/ld: CMakeFiles/oficina_gui.dir/gui/janela_oficina.cpp.o: in function `JanelaOficina::JanelaOficina(QWidget*)':
janela_oficina.cpp:(.text+0x143): undefined reference to `vtable for JanelaOficina'
/usr/bin/ld: CMakeFiles/oficina_gui.dir/gui/janela_oficina.cpp.o:janela_oficina.cpp:(.text+0x171): more undefined references to `vtable for JanelaOficina' follow
collect2: error: ld returned 1 exit status
```

O `Q_OBJECT` só *declara* as funções virtuais do meta-objeto (`metaObject`, `qt_metacast`, `qt_metacall`); quem as *define* é o arquivo `moc_janela_oficina.cpp`, que o moc gera. Sem AUTOMOC, o moc não roda, esse arquivo não existe, e o compilador não tem onde emitir a tabela virtual da `JanelaOficina`. Cada arquivo compila sozinho porque só precisa das declarações; quem descobre a falta é o ligador, ao juntar tudo.

#### Quebra 2: bases invertidas

Troquei a ordem para `class JanelaOficina : public Painel, public QWidget`. Agora o moc rodou, mas o código que ele gerou não compilou:

```
/home/jgabriel/Downloads/POO/Oficina/build/oficina_gui_autogen/DMHXEJ42XS/moc_janela_oficina.cpp:85:42: error: ‘staticMetaObject’ is not a member of ‘Painel’
/home/jgabriel/Downloads/POO/Oficina/build/oficina_gui_autogen/DMHXEJ42XS/moc_janela_oficina.cpp:112:20: error: ‘qt_metacast’ is not a member of ‘Painel’
/home/jgabriel/Downloads/POO/Oficina/build/oficina_gui_autogen/DMHXEJ42XS/moc_janela_oficina.cpp:117:19: error: ‘qt_metacall’ is not a member of ‘Painel’
```

O erro não aponta para nenhum arquivo meu, e sim para o `moc_janela_oficina.cpp` gerado. O moc presume que a **primeira** base é a que vem de `QObject` e escreve, por exemplo, `QMetaObject::SuperData::link<Painel::staticMetaObject>()` para ligar o meta-objeto da janela ao da "superclasse". Só que o `Painel` é o contrato do núcleo e não sabe nada de Qt, então não tem `staticMetaObject`, `qt_metacast` nem `qt_metacall`. Por isso o `QWidget` vem primeiro.

#### Quebra 3: duas bases do Qt

Criei temporariamente, no fim de `gui/janela_oficina.hpp`, uma `class RotuloJanela : public QWidget, public QLabel { Q_OBJECT };`. Saíram mensagens de duas origens diferentes. Primeiro, do **moc**, o gerador de código, ainda na etapa `Automatic MOC for target oficina_gui`:

```
AutoMoc: /home/jgabriel/Downloads/POO/Oficina/gui/janela_oficina.hpp:60:1: warning: Class RotuloJanela inherits from two QObject subclasses QWidget and QLabel. This is not supported!
```

Depois, do **compilador**, ao compilar o `moc_janela_oficina.cpp`:

```
/home/jgabriel/Downloads/POO/Oficina/build/oficina_gui_autogen/DMHXEJ42XS/../../../gui/janela_oficina.hpp:58:7: error: direct base ‘QWidget’ inaccessible in ‘RotuloJanela’ due to ambiguity [-Werror=inaccessible-base]
/home/jgabriel/Downloads/POO/Oficina/build/oficina_gui_autogen/DMHXEJ42XS/moc_janela_oficina.cpp:189:21: error: ‘QObject’ is an ambiguous base of ‘RotuloJanela’
```

Duas coisas me chamaram a atenção. O moc só *avisa* (`warning`): ele gera o código mesmo assim, e quem impede o build é o compilador. E o primeiro erro do compilador nem é o do `QObject`: como o `QLabel` já herda de `QWidget`, a `RotuloJanela` teria dois `QWidget` dentro dela, e o `QWidget` direto ficaria inalcançável (o `-Werror` transformou esse aviso em erro). Logo depois vem o `QObject` ambíguo, no `metaObject()` gerado pelo moc: com dois `QObject` no mesmo objeto, `QObject::d_ptr` não diz de qual dos dois se trata.

### 9. O que mudou de lugar quando o segundo front-end chegou?

Saiu do `main` a sequência "interpretar a placa → escolher o tipo de veículo → criar → pôr na fila → mostrar a fila", que estava escrita à mão em cada seção do terminal. Ela nunca foi coisa de terminal: é o que o balcão da oficina faz quando um carro chega, e a janela precisaria repetir tudo igual. Essa sequência virou o `Balcao` (`receber`, `atenderProximo`, `procurar`) e a função `criarVeiculo`, no núcleo, em `include/oficina/balcao.hpp`; o `main` foi para `terminal/main.cpp`. O "mostrar o estado" virou o contrato `Painel`, com `mostrarFila` e `mostrarRecusa`: o balcão avisa o painel sem saber quem está do outro lado, e o `PainelTerminal` imprime enquanto a `JanelaOficina` preenche a lista e o status. O `descrever(MotivoPlaca)` não precisou mudar: ele já estava no núcleo desde a v2.0, em `src/placa.cpp`, e por isso a janela mostra o motivo da recusa com o mesmo texto que o terminal, sem nenhum `switch` sobre o motivo do lado do Qt.

### 10. Como o projeto constrói com e sem a interface gráfica?

Pela opção `OFICINA_GUI` do `CMakeLists.txt`, ligada por padrão. `make` constrói tudo: a `oficina_lib`, o `oficina` (terminal) e o `oficina_gui`. `make GUI=OFF` constrói só a biblioteca e o terminal; por dentro, o `Makefile` repassa `-DOFICINA_GUI=$(GUI)`, então é o mesmo que `cmake -S . -B build -DOFICINA_GUI=OFF`. Com `OFF`, o `find_package(Qt6 REQUIRED COMPONENTS Widgets)` nem chega a ser executado, porque ele, o `set(CMAKE_AUTOMOC ON)` e o alvo `oficina_gui` estão todos dentro do `if(OFICINA_GUI)`. Por isso o núcleo e o terminal constroem numa máquina sem Qt instalado, e `make GUI=OFF 2>&1 | grep -i qt` não mostra nada.

### 11. Por que o Qt cria com `new` sem `delete`, e quem é dono de quê na Oficina?

Porque no Qt cada widget é criado com um pai, e a árvore de objetos é a disciplina de posse: quando o pai é destruído, ele destrói os filhos. O `new` sem `delete` não é vazamento, é posse declarada pelo pai, do mesmo jeito que na `FilaDe` a posse é declarada pelo `unique_ptr`. São duas disciplinas diferentes, e cada uma vale do seu lado. Na Oficina, a `JanelaOficina` é dona dos widgets (campo da placa, caixa do tipo, botões, lista e status) pela árvore do Qt. O `Balcao` é membro da janela, por valor, então morre com ela; ele é dono da `FilaDeServico`, que é dona de cada `Veiculo` por `unique_ptr`. A fronteira entre as duas disciplinas é o `mostrarFila`: ele percorre a fila só lendo, pede a `ordemDeServico()` de cada veículo e escreve uma linha de texto no `QListWidget`. Nenhuma posse atravessa: a lista guarda texto, não veículos, e nenhum `Veiculo` passa para o lado do Qt.

### 12. Por que o Qt proíbe duas bases `QObject`?

Porque um `QObject` tem identidade: nome, pai, lista de filhos, conexões de sinais e slots, o meta-objeto. Duas bases `QObject` seriam duas identidades no mesmo objeto, com dois pais possíveis e duas listas de filhos, e perguntas como "quem é o pai deste widget?" ou "a qual conexão este sinal pertence?" deixariam de ter uma resposta só. A quebra 3 mostra isso: o código gerado pelo moc escreve `QObject::d_ptr` e o compilador não sabe de qual dos dois `QObject` se trata. A herança virtual juntaria as duas bases à força, mas o Qt prefere proibir, porque o caso não faz sentido no domínio dele: um objeto não pode ser dois widgets ao mesmo tempo. A herança múltipla que funciona é a da `JanelaOficina`: uma base do Qt, que dá a identidade, e um contrato sem estado, o `Painel`, que só promete comportamento, como o `Recarregavel` do `CarroEletrico`.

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

Unidade III:

Claude (Anthropic): resumiu o enunciado e montou o passo a passo, escreveu o código dos passos (o contador por CRTP, o template `FilaDe`, as exceções, a validação da placa, a busca na fila e as seções 4 e 5 do `main`), me auxiliou na verificação das três quebras.

Claude errou: ao transformar a fila em template, escreveu `using Base::const_iterator;`, como estava na fila antiga. O compilador recusou (`'const_iterator' does not name a type`), porque dentro de um template o nome depende de T e precisa de `typename`. A correção foi `using const_iterator = typename Base::const_iterator;`.

Unidade III, segundo front-end:

Claude (Anthropic): me ajudou a instalar o Qt 6, montou o passo a passo a partir do enunciado, escreveu a janela ligada ao `Balcao`, fez comigo as três quebras do Qt, também verificou o portão: `-Werror` passando nos três alvos e o núcleo sem nenhum `Q`.

Claude errou: no roteiro, ele previu que a quebra 3 daria um erro do moc e o erro de `QObject` ambíguo. Na prática, o moc só deu um `warning` e gerou o código mesmo assim, e o primeiro erro do compilador foi outro (`direct base 'QWidget' inaccessible ... [-Werror=inaccessible-base]`), que ele não tinha previsto. Registrei o que o terminal mostrou, não o que o roteiro dizia.
