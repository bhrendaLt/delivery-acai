# Açaí&Cia — Delivery de Sorvete e Açaí (C++17)

Sistema de gerenciamento de pedidos da açaiteria e sorveteria **Açaí&Cia**, desenvolvido em C++17 para a disciplina de Programação Orientada a Objetos (UFPB 2026.2). O projeto modela itens vendáveis de um cardápio de delivery com precificação polimórfica, personalização de complementos para tigelas de açaí e encapsulamento do carrinho de compras.

A arquitetura utiliza posse exclusiva via ponteiros inteligentes (`std::unique_ptr`), verificação estática de contratos de herança em tempo de compilação (`static_assert`) e compilação estrita sem avisos (`-Werror`).

## Como compilar e executar

```bash
make           # Configura o CMake e compila a biblioteca e o executável
make roda      # Compila e executa o programa de demonstração
make verifica  # Compila com -Werror, executa e valida a saída final vivos=0
make limpa     # Remove o diretório build/
```

## Arquitetura das Classes

| Classe | Papel no Domínio | Forma de Herança |
| :--- | :--- | :--- |
| `ItemCardapio` | Base abstrata para qualquer produto comercializável da Açaí&Cia | Classe base polimórfica abstrata |
| `Personalizavel` | Contrato para itens que aceitam acréscimo de complementos | Interface pura (sem atributos) |
| `AcaiMontado` | Tigela de açaí com volume e adicionais escolhidos pelo cliente | Herança pública múltipla (`ItemCardapio`, `Personalizavel`), `final` |
| `Picole` | Picolé pronto com sabor fixo e opção de cobertura de chocolate | Herança pública simples (`ItemCardapio`), `final` |
| `Carrinho` | Coleção encapsulada dos itens do pedido de um cliente | Herança privada de `std::vector<std::unique_ptr<ItemCardapio>>` |

## Saída de `make roda`

```text
=== 1. o acervo polimorfico ===
[Item: Tigela Açaí&Cia Tradicional] Tigela 300ml (Granola, Banana) | Total: R$ 18.00
[Item: Tigela Açaí&Cia Especial] Tigela 500ml (Leite em po, Morango, Pacoca) | Total: R$ 25.50
[Item: Picolé Açaí&Cia Gourmet] Picole sabor Maracuja com cobertura de chocolate | Total: R$ 8.50
=== 2. os operadores ===
Pedido Açaí&Cia (2 itens):
- [Item: Tigela Açaí&Cia Cupuacu] Tigela 400ml (Castanha) | Total: R$ 18.00
- [Item: Picolé Açaí&Cia Fruta] Picole sabor Uva tradicional | Total: R$ 4.50
Subtotal do pedido: R$ 22.50
=== 3. os contadores ===
dentro do escopo:
vivos=2 criados=7
depois do escopo:
vivos=0
```