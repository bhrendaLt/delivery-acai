# Decisões de Projeto — Açaí&Cia

## 1. Por que a base é abstrata?
No domínio do delivery da **Açaí&Cia**, um `ItemCardapio` genérico não existe para venda isolada: não há como saber seu preço final (`calcular_preco()`) nem seus ingredientes (`descricao_detalhada()`) sem saber se o pedido é uma tigela montada ou um picolé pronto. Se a base tivesse um corpo padrão retornando `0.0` ou texto vazio, o sistema permitiria cadastrar produtos sem preço real ou sem composição no pedido do cliente.

## 2. Por que cada herança é da forma que é?
* **Herança pública (`AcaiMontado` e `Picole` de `ItemCardapio`):** Todo açaí montado e todo picolé *é um* item vendável do cardápio da Açaí&Cia, podendo ser armazenado e cobrado uniformemente no acervo do pedido.
* **Herança múltipla (`AcaiMontado` de `ItemCardapio` e `Personalizavel`):** Apenas o açaí na tigela aceita adição dinâmica de complementos pelo cliente (picolés vêm lacrados de fábrica), fazendo sentido que `AcaiMontado` cumpra o contrato sem estado de `Personalizavel` sem contaminar a classe base.
* **Herança privada (`Carrinho` de `std::vector<std::unique_ptr<ItemCardapio>>`):** Um carrinho de compras *é implementado com* uma lista interna, mas *não é um* vetor genérico; deixamos de expor `erase`, `clear`, `insert` e `operator[]` para impedir que código externo apague itens arbitrariamente ou insira ponteiros nulos sem passar pela validação do carrinho.

## 3. Quem é dono de quê?
O `Carrinho` (e o `std::vector` na demonstração do acervo) detém a posse exclusiva de cada `ItemCardapio` alocado dinamicamente por meio de `std::unique_ptr<ItemCardapio>`. Quando um item é movido para o carrinho via `std::move`, o carrinho passa a ser seu único dono e garante automaticamente a chamada aos destrutores virtuais quando sai de escopo.

## 4. Por que cada operador é membro ou livre?
* **`operator<<` (função livre):** O operando da esquerda é um `std::ostream` (`std::cout`), classe da biblioteca padrão que não podemos modificar para adicionar métodos membros.
* **`operator+=` (método membro de `Carrinho`):** O operando da esquerda é o próprio `Carrinho` que está sendo modificado ao receber um novo item, retornando `*this` por referência para manter a semântica natural de atribuição composta do C++.

## Registro de uso de Assistente de IA
Foi utilizado o assistente Gemini para estruturar os arquivos de configuração do CMake/Makefile, revisar as flags estritas de compilação (`-Wconversion`, `-Wold-style-cast`) e conferir as asserções de `<type_traits>` em `contrato.hpp`. Durante a montagem, foi necessário corrigir manualmente cortes de colagem no `CMakeLists.txt`, remover uma pasta duplicada criada no clone inicial e validar que a saída final de `make verifica` imprimisse exatamente `vivos=0`.
---

## Unidade III

### 5. Por que a sua classe virou um template?
A antiga coleção `Carrinho` era especializada exclusivamente para ponteiros de itens do cardâpio, mas a operação da Açaí&Cia também precisa manter listas encapsuladas de registros operacionais do turno (como eventos de abertura de caixa e auditoria de cupons) sem duplicar a lógica de armazenamento e formataãão. Generalizar para `Colecao<T>` elimina a necessidade de escrever e manter duas ou três classes de coleção idênticas mudando apenas o tipo armazenado.

### 6. Qual a razão de domínio de cada restrição?
- **`!std::is_reference_v<T>`:** A coleção do sistema de delivery é dona dos dados enfileirados entre etapas do atendimento; armazenar referências criaria referências pendentes assim que o escopo de origem terminasse.
- **`!std::is_arithmetic_v<T>`:** No domínio da Açaí&Cia, listas operacionais representam produtos vendáveis ou registros auditáveis identificáveis, nunca números primitivos isolados sem contexto de negócio.

### 7. Por que cada operação de erro tem a forma que tem?
- **`std::optional<double>` (`buscarDescontoCupom`):** Consultar um código promocional que pode não existir é uma resposta esperada no fluxo de checkout — quem chama apenas verifica se há desconto para aplicar ou segue com o preço integral.
- **`std::variant<std::unique_ptr<AcaiMontado>, MotivoRecusaPedido>` (`interpretarPedidoAcai`):** Na montagem de uma tigela, o atendente ou interface precisa saber exatamente qual regra falhou (nome vazio, volume fora da faixa, preço inválido ou excesso de complementos) para orientar o cliente a corrigir o pedido.
- **Exceção (`exigirPedidoAcai` / `ErroPedidoInvalido`):** Quando um fluxo interno exige um pedido já validado para prosseguir e recebe dados inválidos, não há valor válido a devolver; interromper o fluxo desenrolando a pilha impede o registro de pedidos corrompidos.

### 8. Por que a base do CRTP não é virtual, e por que o construtor é protegido?
`ContadorInstancias<T>` não é uma abstração polimórfica usada para manipular objetos heterogêneos via ponteiro base, então não precisa pagar o custo de tabela virtual (`vptr`) nem de destrutor virtual. O construtor, o construtor de cópia e o destrutor são `protected` para impedir que código externo instancie contadores avulsos fora das classes concretas do cardápio que realmente devem ser contabilizadas.

### O que o compilador disse (Quebras V1)

#### Quebra 1 — Instanciação com `T` proibido (`Colecao<int>`)
Disparou o segundo `static_assert` (`!std::is_arithmetic_v<T>`) na definição de `Colecao<T>`:
```text
/home/brenda/delivery-acai/include/delivery/colecao.hpp: In instantiation of ‘c��, delivery::Colecao<int>’:
/home/brenda/delivery-acai/src/main.cpp:76:58:   required from here
   76 | g_operacoes; Colecao<int> quebra1;
      |                           ^~~~~~~
/home/brenda/delivery-acai/include/delivery/colecao.hpp:17:25: error: static assertion failed: Colecao<T> do dominio Acai&Cia nao armazena numeros primitivos soltos; use itens ou registros textuais.
   17 |    static_assert(!std::is_arithmetic_v<T>,
      |                   ~~~~~^~~~~~~~~~~~~~~~~~~~~
/home/brenda/delivery-acai/include/delivery/colecao.hpp:17:25: note: ‘!(bool)std::is_arithmetic_v<int>’ evaluates to false
```

#### Quebra 2 — Troca de `if constexpr` por `if` comum
Sem `if constexpr`, o compilador tenta compilar ambos os ramos para cada `T`: para `T = std::unique_ptr<ItemCardapio>` falha o ramo `oss << "- Registro: " << item`, e para `T = std::string` falha o ramo `item->resumo_pedido()`:
```text
/home/brenda/delivery-acai/include/delivery/colecao.hpp: In instantiation of ‘std::string delivery::Colecao<T>::resumoItens() const [with T = std::unique_ptr<delivery::ItemCardapio>; std::string = std::__cxx11::basic_string<char>]’:
/home/brenda/delivery-acai/include/delivery/colecao.hpp:40:39: error: no match for ‘operator<<’ (operand types are ‘std::basic_ostream<char>’ and ‘const std::unique_ptr<delivery::ItemCardapio>’)
   40 |  oss << "- Registro: " << item << "\n";
      |  ~~~~~~~~~~~~~~~~~~~~~~^~~~~~~

/home/brenda/delivery-acai/include/delivery/colecao.hpp: In instantiation of ‘std::string delivery::Colecao<T>::resumoItens() const [with T = std::__cxx11::basic_string<char>; std::string = std::__cxx11::basic_string<char>]’:
/home/brenda/delivery-acai/include/delivery/colecao.hpp:38:32: error: base operand of ‘->’ has non-pointer type ‘const std::__cxx11::basic_string<char>’
   38 |         oss << "- " << item->resumo_pedido() << "\n";
      |                        ^~~~
```

#### Quebra 3 — Novo valor em `MotivoRecusaPedido` sem tratamento no `switch`
Ao adicionar `ItemIndisponivel = 5` no `enum class MotivoRecusaPedido` sem cobri­-lo no `switch` de `descrever`, o portão de avisos barrou a compilação com `[-Werror=switch]`:
```text
/home/brenda/delivery-acai/src/erros.cpp: In function ‘std::str