#ifndef DELIVERY_CARRINHO_HPP
#define DELIVERY_CARRINHO_HPP

#include "delivery/item_cardapio.hpp"

#include <memory>
#include <ostream>
#include <vector>

namespace delivery {

using BaseCarrinho = std::vector<std::unique_ptr<ItemCardapio>>;

class Carrinho : private BaseCarrinho {
public:
    Carrinho() = default;

    // R9: reexposicao seletiva da interface do conteiner base
    using BaseCarrinho::begin;
    using BaseCarrinho::end;
    using BaseCarrinho::size;
    using BaseCarrinho::empty;

    // R12: operador membro += que altera o objeto da esquerda e retorna *this
    Carrinho& operator+=(std::unique_ptr<ItemCardapio> item);

    double valor_total() const;
};

std::ostream& operator<<(std::ostream& os, const Carrinho& carrinho);

} // namespace delivery

#endif