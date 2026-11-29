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