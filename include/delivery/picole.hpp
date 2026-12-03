#ifndef DELIVERY_PICOLE_HPP
#define DELIVERY_PICOLE_HPP

#include "delivery/contador_instancias.hpp"
#include "delivery/item_cardapio.hpp"

#include <string>

namespace delivery {

class Picole final : public ItemCardapio,
                     public ContadorInstancias<Picole> {
private:
    std::string sabor_;
    bool cobertura_chocolate_;

public:
    Picole(std::string nome, double preco_base, std::string sabor, bool cobertura_chocolate);

    double calcular_preco() const override;
    std::string descricao_detalhada() const override;
};

} // namespace delivery

#endif
