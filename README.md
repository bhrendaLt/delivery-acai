# Açaí&Cia — Sistema de Pedidos e Delivery

O **Açaí&Cia** é um sistema de gerenciamento de cardápio e pedidos para uma açaiteria e sorveteria. Na evolução para a **Unidade III**, o projeto generalizou o armazenamento em um template de classe restrito (`Colecao<T>`) com `if constexpr`, substituiu os contadores manuais por CRTP (`ContadorInstancias<T>`) e passou a declarar erros nos tipos de retorno com `std::optional`, `std::variant` + `enum class` e exceções derivadas de `std::runtime_error`.

## Compilação e Execução

- `make`: configura e compila com CMake (C++17 estrito)
- `make roda`: compila e executa a demonstração completa (5 seções)
- `make verifica`: compila sob o portão `-Werror`, executa e valida `vivos=0`
- `make limpa`: remove o diretório `build/`
