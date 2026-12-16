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
   - Utiliza `QFormLayout`, `QComboBox`, `QSpinBox`, `QCheckBox`, `QListWidget`, `QPushButton`, `QLabel` e `QMessageBox` para captura de pedidos e feedback visual de validações e exceções do domínio.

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