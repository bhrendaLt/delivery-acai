#ifndef DELIVERY_PICOLE_HPP
#define DELIVERY_PICOLE_HPP

#include "delivery/item_cardapio.hpp"

#include <string>

namespace delivery {

class Picole final : public ItemCardapio {
private:
    std::string sabor_;
    bool cobertura_chocolate_;

    static int vivos_;
    static int criados_;

public:
    Picole(std::string nome, double preco_base, std::string sabor, bool cobertura_chocolate);
    ~Picole() override;

    double calcular_preco() const override;
    std::string descricao_detalhada() const override;

    static int vivos() noexcept;
    static int criados() noexcept;
};

} // namespace delivery

#endif