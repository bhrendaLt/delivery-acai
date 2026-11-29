#include "delivery/item_cardapio.hpp"

#include <iomanip>
#include <sstream>
#include <utility>

namespace delivery {

ItemCardapio::ItemCardapio(std::string nome, double preco_base)
    : nome_(std::move(nome)), preco_base_(preco_base) {}

double ItemCardapio::preco_base() const noexcept {
    return preco_base_;
}

const std::string& ItemCardapio::nome() const noexcept {
    return nome_;
}

std::string ItemCardapio::resumo_pedido() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2);
    oss << "[Item: " << nome_ << "] "
        << descricao_detalhada()
        << " | Total: R$ " << calcular_preco();
    return oss.str();
}

std::ostream& operator<<(std::ostream& os, const ItemCardapio& item) {
    return os << item.resumo_pedido();
}

} // namespace delivery