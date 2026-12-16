# Decisões Arquiteturais e Evidências de Build — v3.0 (Açaí&Cia)

Este documento registra as decisões de arquitetura tomadas na Unidade III para acoplar uma interface gráfica **Qt 6** ao domínio do sistema **Açaí&Cia**, mantendo o núcleo (`delivery_lib`) 100% livre de dependências gráficas e compilável em ambientes *headless*.

---

## 1. Arquitetura em Camadas e Separação de Responsabilidades

1. **Núcleo de Domínio (`delivery_lib`) — Zero Qt:**
   - Contém todas as regras de negócio (`ItemCardapio`, `AcaiMontado`, `Picole`, `Carrinho`, `Colecao<T>`, `Apresentavel` e a hierarquia de exceções).
   - Não inclui nenhum cabeçalho `<Q*>` e não linka bibliotecas do Qt, garantindo portabilidade para servidores e CLI (`delivery_app`).
2. **Desacoplamento via Interface Pura (`delivery::Apresentavel`):**
   - Contrato abstrato em C++ padrão (`virtual std::string resumoLinha() const = 0;`) usado pela camada gráfica para renderizar itens do carrinho sem acoplar widgets a detalhes internos das entidades.
3. **Camada de Apresentação Qt 6 (`delivery_gui`):**
   - `gui::JanelaAcai` herda de `QWidget` (primeira base, obrigatória para o `moc`) e de `delivery::Apresentavel`.
   - Utiliza `QVBoxLayout` e `QHBoxLayout` aninhados, `QLineEdit`, `QPushButton`, `QListWidget`, `QLabel` e `QMessageBox` para captura de pedidos e feedback visual de validações (`std::variant`) e exceções do domínio.

---

## 2. Evidências das 3 Quebras Obrigatórias de Build (Bloco D)

### Quebra 1: Desativar `CMAKE_AUTOMOC` (`set(CMAKE_AUTOMOC OFF)`)

* **O que foi alterado:** `set(CMAKE_AUTOMOC ON)` foi alterado para `set(CMAKE_AUTOMOC OFF)` no `CMakeLists.txt`.
* **Erro real obtido (`ld.bfd`):**
  ```text
  /usr/bin/x86_64-linux-gnu-ld.bfd: CMakeFiles/delivery_gui.dir/src/gui/janela_acai.cpp.o: in function `gui::JanelaAcai::JanelaAcai(QWidget*)':
  janela_acai.cpp:(.text+0x78): undefined reference to `vtable for gui::JanelaAcai'
  /usr/bin/x86_64-linux-gnu-ld.bfd: CMakeFiles/delivery_gui.dir/src/gui/main_gui.cpp.o: in function `gui::JanelaAcai::~JanelaAcai()':
  main_gui.cpp:(.text._ZN3gui10JanelaAcaiD2Ev[_ZN3gui10JanelaAcaiD5Ev]+0x13): undefined reference to `vtable for gui::JanelaAcai'
  collect2: error: ld returned 1 exit status
```
* **Diagnóstico técnico:** A macro `Q_OBJECT` declara métodos virtuais (`metaObject()`, `qt_metacast()`, `qt_metacall()`) cuja implementação e tabela virtual (`vtable`) são geradas automaticamente pelo *Meta-Object Compiler* (`moc`) em `moc_janela_acai.cpp`. Sem `CMAKE_AUTOMOC ON`, o código do `moc` não é gerado nem compilado, resultando em falha de linkedição (`undefined reference to vtable`).

### Quebra 2: Inverter a ordem da herança múltipla (`Apresentavel` antes de `QWidget`)

* **O que foi alterado:** A declaração em `include/gui/janela_acai.hpp` foi invertida de `class JanelaAcai final : public QWidget, public delivery::Apresentavel` para `class JanelaAcai final : public delivery::Apresentavel, public QWidget`.
* **Erro real obtido (`GCC 15.2.0` ao compilar `moc_janela_acai.cpp`):**
  ```text
  /home/brenda/delivery-acai/build/delivery_gui_autogen/BMPI5EA7AM/moc_janela_acai.cpp:65:58: error: ‘staticMetaObject’ is not a member of ‘delivery::Apresentavel’
     65 | elivery::Apresentavel::staticMetaObject>(),
        |                        ^~~~~~~~~~~~~~~~
  /home/brenda/delivery-acai/build/delivery_gui_autogen/BMPI5EA7AM/moc_janela_acai.cpp:100:36: error: ‘qt_metacast’ is not a member of ‘delivery::Apresentavel’
    100 | elivery::Apresentavel::qt_metacast(_clname);
        |                        ^~~~~~~~~~~
  /home/brenda/delivery-acai/build/delivery_gui_autogen/BMPI5EA7AM/moc_janela_acai.cpp:105:35: error: ‘qt_metacall’ is not a member of ‘delivery::Apresentavel’
    105 | elivery::Apresentavel::qt_metacall(_c, _id, _a);
        |                        ^~~~~~~~~~~
        ```
- **Diagnóstico técnico:** O `moc` assume por convenção que a **primeira classe base** na lista de herança múltipla é a superclasse `QObject` (ou derivada de `QObject`). Ao colocar `delivery::Apresentavel` primeiro, o `moc` gerou chamadas para `Apresentavel::staticMetaObject`, `qt_metacast` e `qt_metacall`, que não existem em interfaces C++ puras.

        ---

### Quebra 3: Herdar de duas classes derivadas de QObject (QWidget e QLabel)

* **O que foi alterado:** Testada a declaração `class JanelaDiamante : public QWidget, public QLabel { Q_OBJECT };` passando pelo moc e pelo g++.
* **Erro real obtido (`GCC 15.2.0 + moc`):**
```text
/tmp/q3.hpp:3:7: warning: direct base ‘QWidget’ inaccessible in ‘JanelaDiamante’ due to ambiguity [-Winaccessible-base]
    3 | class JanelaDiamante : public QWidget, public QLabel { Q_OBJECT };
      |       ^~~~~~~~~~~~~~
/tmp/moc_q3.cpp:65:48: error: ‘QObject’ is an ambiguous base of ‘JanelaDiamante’
   65 | static_cast<JanelaDiamante *>(_o);
      |                                 ^
/tmp/moc_q3.cpp:74:21: error: ‘QObject’ is an ambiguous base of ‘JanelaDiamante’
   74 |     return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
      |                     ^~~~~
/tmp/moc_q3.cpp:84:32: error: ‘QWidget’ is an ambiguous base of ‘JanelaDiamante’
   84 | urn QWidget::qt_metacast(_clname);
      |     ~~~~~~~~~~~~~~~~~~~~^~~~~~~~~
      ```
- **Diagnóstico técnico:** Como `QLabel` já herda de `QFrame` que herda de `QWidget` (e ambos herdam de `QObject` sem herança virtual), herdar simultaneamente de `QWidget` e `QLabel` cria uma **herança diamante ambígua**. O `QObject` não suporta herança virtual nem múltiplas instâncias de `QObject` na mesma classe; componentes filhos devem ser compostos por **composição** (`QLabel*` como ponteiro membro), nunca por herança múltipla.

---

## 3. Verificação de Build Duplo e Conformidade com `-Werror`

- **Modo completo (`cmake -B build -DBUILD_GUI=ON`):** Gera `libdelivery_lib.a`, `delivery_app` (CLI) e `delivery_gui` (Qt 6) sem nenhum warning sob `-Wall -Wextra -Wpedantic -Werror`.
- **Modo headless (`cmake -B build -DBUILD_GUI=OFF` / `make sem_gui`):** Ignora `find_package(Qt6)` e compila apenas `libdelivery_lib.a` e `delivery_app`, comprovando a independência total do domínio.

---

## 4. Unidade III — O Segundo Front-End (Bloco E)

### 9. O que mudou de lugar no seu código para que a GUI fosse possível?
Para desacoplar a apresentação do núcleo, o contrato de exibição textual (`delivery::Apresentavel`) e a função de tradução dos motivos de recusa (`std::variant`) foram consolidados na biblioteca `delivery_lib` (`include/delivery/`), deixando no `src/main.cpp` apenas o loop de leitura/escrita de console (`std::cin`/`std::cout`). Com isso, tanto o executável de terminal (`delivery_app`) quanto a janela gráfica (`delivery_gui`) consomem as mesmas regras de negócio, exceções e formatação de itens sem duplicar lógica de domínio.

### 10. Como se liga e desliga a GUI, e o que acontece com o `find_package` quando ela está desligada?
A interface gráfica é controlada pela opção `BUILD_GUI` no `CMakeLists.txt`: usa-se `cmake -B build -DBUILD_GUI=ON && cmake --build build` para compilar o núcleo, o terminal e a GUI, e `cmake -B build-sem-gui -DBUILD_GUI=OFF && cmake --build build-sem-gui` (ou `make sem_gui`) para compilar apenas o núcleo e o terminal. Quando `BUILD_GUI=OFF`, todo o bloco condicional `if(BUILD_GUI)` é ignorado — logo, `find_package(Qt6 REQUIRED COMPONENTS Widgets)`, `CMAKE_AUTOMOC` e o alvo `delivery_gui` sequer são avaliados, permitindo compilar o projeto em máquinas sem Qt instalado.

### 11. O Qt cria widgets com `new` e você não escreve `delete`. Isso contradiz o que você aprendeu sobre posse?
Não contradiz, pois o Qt adota uma disciplina determinística de posse baseada na árvore de objetos (`QObject`): ao passar `this` (a `JanelaAcai`) como pai dos layouts e widgets filhos criados com `new`, a janela assume a posse exclusiva deles e os destrói automaticamente em cascata no seu destrutor. No projeto, a fronteira de posse é nítida: a `JanelaAcai` é dona dos widgets da interface via árvore de objetos do Qt, o `Carrinho` e a `Colecao<T>` são donos das entidades de domínio via ponteiros inteligentes (`std::unique_ptr`), e a ponte entre os dois lados (`delivery::Apresentavel::resumoLinha()`) devolve apenas uma `std::string` por valor, sem transferir posse entre camadas.

### 12. O Qt proíbe duas bases `QObject` em vez de resolvê-las com herança virtual. Por quê?
Porque um `QObject` não representa apenas dados compartilháveis, mas uma identidade única na árvore de objetos: ele possui `objectName`, um único ponteiro de pai (`parent()`), uma lista própria de filhos (`children()`), meta-objeto (`QMetaObject`) e conexões de sinais/slots. Mesmo que a herança virtual unificasse a subestrutura em memória, a classe resultante continuaria tentando fundir duas identidades incompatíveis de janela/widget (`QWidget` e `QLabel`), tornando ambíguo quem é o pai, qual geometria prevalece e qual meta-objeto responde aos sinais. Por isso o Qt proíbe herança múltipla de `QObject` e exige composição.

### Uso de Assistente de IA
Foi utilizado o assistente Gemini para revisar a estrutura do `CMakeLists.txt` (isolamento do bloco `BUILD_GUI` e flags `-Werror`), estruturar os layouts/widgets da `JanelaAcai` em Qt 6 sem arquivos `.ui` e validar os testes em ambiente *headless* (`QT_QPA_PLATFORM=offscreen` devido a falha no WSLg local). Durante o processo, o assistente chegou a sugerir caminhos de diretório inexistentes (`include/core/` em vez de `include/delivery/`) no `README.md`, o que foi corrigido antes da entrega.