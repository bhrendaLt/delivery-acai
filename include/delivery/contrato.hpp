#ifndef DELIVERY_CONTRATO_HPP
#define DELIVERY_CONTRATO_HPP

#include "delivery/acai_montado.hpp"
#include "delivery/carrinho.hpp"
#include "delivery/item_cardapio.hpp"
#include "delivery/personalizavel.hpp"
#include "delivery/picole.hpp"

#include <type_traits>

// (a) R5: a base e abstrata
static_assert(std::is_abstract_v<delivery::ItemCardapio>,
              "Contrato R5: ItemCardapio deve ser uma classe base abstrata.");

// (b) R5: a base tem destrutor virtual
static_assert(std::has_virtual_destructor_v<delivery::ItemCardapio>,
              "Contrato R5: ItemCardapio deve declarar destrutor virtual.");

// (c) R5: a base nao e copiavel
static_assert(!std::is_copy_constructible_v<delivery::ItemCardapio> &&
                  !std::is_copy_assignable_v<delivery::ItemCardapio>,
              "Contrato R5: ItemCardapio nao pode ser copiavel nem atribuivel por copia.");

// (d) R6: a interface pura e abstrata, tem destrutor virtual e nao possui dados
static_assert(std::is_abstract_v<delivery::Personalizavel> &&
                  std::has_virtual_destructor_v<delivery::Personalizavel> &&
                  sizeof(delivery::Personalizavel) == sizeof(void*),
              "Contrato R6: Personalizavel deve ser interface pura sem membros de dados.");

// (e) R7: as concretas nao sao abstratas e sao final
static_assert(!std::is_abstract_v<delivery::AcaiMontado> && std::is_final_v<delivery::AcaiMontado>,
              "Contrato R7: AcaiMontado deve ser concreta e marcada como final.");
static_assert(!std::is_abstract_v<delivery::Picole> && std::is_final_v<delivery::Picole>,
              "Contrato R7: Picole deve ser concreta e marcada como final.");

// (f) R7: as concretas convertem para a base (heranca publica)
static_assert(std::is_convertible_v<delivery::AcaiMontado*, delivery::ItemCardapio*>,
              "Contrato R7: AcaiMontado deve herdar publicamente de ItemCardapio.");
static_assert(std::is_convertible_v<delivery::Picole*, delivery::ItemCardapio*>,
              "Contrato R7: Picole deve herdar publicamente de ItemCardapio.");

// (g) R8: a classe de heranca multipla deriva das duas bases
static_assert(std::is_base_of_v<delivery::ItemCardapio, delivery::AcaiMontado>,
              "Contrato R8: AcaiMontado deve derivar de ItemCardapio.");
static_assert(std::is_base_of_v<delivery::Personalizavel, delivery::AcaiMontado>,
              "Contrato R8: AcaiMontado deve derivar de Personalizavel.");

// (h) R9: Carrinho deriva do conteiner, mas nao converte para ele (heranca privada)
static_assert(std::is_base_of_v<delivery::BaseCarrinho, delivery::Carrinho>,
              "Contrato R9: Carrinho deve derivar de std::vector<std::unique_ptr<ItemCardapio>>.");
static_assert(!std::is_convertible_v<delivery::Carrinho*, delivery::BaseCarrinho*>,
              "Contrato R9: A heranca de Carrinho deve ser privada, impedindo conversao para o conteiner.");

#endif