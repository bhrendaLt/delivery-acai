#include "delivery/carrinho.hpp"

#include <iomanip>
#include <utility>

namespace delivery {

Carrinho& Carrinho::operator+=(std::unique_ptr<ItemCardapio> item) {
    if (item) {
        push_back(std::move(item));
    }
    return *this;
}

double Carrinho::valor_total() const {
    double total = 0.0;
    for (const auto& item : *this) {
        total += item->calcular_preco();
    }
    return total;
}

std::ostream& operator<<(std::ostream& os, const Carrinho& carrinho) {
    os << "Pedido Açaí&Cia (" << carrinho.size() << " itens):\n";
    for (const auto& item : carrinho) {
        os << "  - " << *item << "\n";
    }
    os << std::fixed << std::setprecision(2)
       << "Subtotal do pedido: R$ " << carrinho.valor_total();
    return os;
}

} // namespace delivery