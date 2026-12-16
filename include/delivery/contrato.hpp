#ifndef DELIVERY_CONTRATO_HPP
#define DELIVERY_CONTRATO_HPP

#include "delivery/acai_montado.hpp"
#include "delivery/apresentavel.hpp"
#include "delivery/carrinho.hpp"
#include "delivery/colecao.hpp"
#include "delivery/contador_instancias.hpp"
#include "delivery/erros.hpp"
#include "delivery/item_cardapio.hpp"
#include "delivery/personalizavel.hpp"
#include "delivery/picole.hpp"

#include <memory>
#include <string>
#include <type_traits>
#include <vector>

static_assert(std::is_abstract_v<delivery::ItemCardapio>,
              "R5: ItemCardapio deve ser uma classe base abstrata.");
static_assert(std::has_virtual_destructor_v<delivery::ItemCardapio>,
              "R5: ItemCardapio deve possuir destrutor virtual.");
static_assert(!std::is_copy_constructible_v<delivery::ItemCardapio>,
              "R5: ItemCardapio nao pode ser copiavel por valor.");
static_assert(std::is_abstract_v<delivery::Personalizavel> && sizeof(delivery::Personalizavel) == sizeof(void*),
              "R6: Personalizavel deve ser interface pura sem atributos.");
static_assert(std::is_abstract_v<delivery::Apresentavel> && sizeof(delivery::Apresentavel) == sizeof(void*),
              "C4: Apresentavel deve ser interface pura sem atributos.");
static_assert(!std::is_abstract_v<delivery::AcaiMontado> && std::is_final_v<delivery::AcaiMontado>,
              "R7: AcaiMontado deve ser concreta e final.");
static_assert(!std::is_abstract_v<delivery::Picole> && std::is_final_v<delivery::Picole>,
              "R7: Picole deve ser concreta e final.");
static_assert(std::is_convertible_v<delivery::AcaiMontado*, delivery::ItemCardapio*>,
              "R7: AcaiMontado deve converter publicamente para ItemCardapio.");
static_assert(std::is_base_of_v<delivery::ItemCardapio, delivery::AcaiMontado> &&
                  std::is_base_of_v<delivery::Personalizavel, delivery::AcaiMontado>,
              "R8: AcaiMontado deve derivar de ItemCardapio e Personalizavel.");
static_assert(std::is_base_of_v<std::vector<std::unique_ptr<delivery::ItemCardapio>>, delivery::Carrinho>,
              "R9: Carrinho deve derivar de std::vector<std::unique_ptr<ItemCardapio>>.");
static_assert(!std::is_convertible_v<delivery::Carrinho*, std::vector<std::unique_ptr<delivery::ItemCardapio>>*>,
              "R9: Carrinho nao pode converter publicamente para std::vector (heranca privada).");

static_assert(!std::is_same_v<delivery::Colecao<std::unique_ptr<delivery::ItemCardapio>>,
                              delivery::Colecao<std::string>>,
              "T1: Instancias de Colecao<T> para tipos distintos devem ser tipos diferentes.");
static_assert(!std::is_convertible_v<delivery::Colecao<std::string>*,
                                     delivery::Colecao<std::unique_ptr<delivery::ItemCardapio>>*>,
              "T1: Nao deve existir conversao entre instancias diferentes de Colecao<T>.");
static_assert(std::is_base_of_v<delivery::ContadorInstancias<delivery::AcaiMontado>, delivery::AcaiMontado> &&
                  std::is_base_of_v<delivery::ContadorInstancias<delivery::Picole>, delivery::Picole>,
              "T4: Cada classe concreta deve herdar de seu proprio ContadorInstancias<T>.");
static_assert(!std::has_virtual_destructor_v<delivery::ContadorInstancias<delivery::AcaiMontado>>,
              "T4: Base CRTP nao deve pagar destrutor virtual.");

#endif
