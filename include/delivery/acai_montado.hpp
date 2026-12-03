#ifndef DELIVERY_ACAI_MONTADO_HPP
#define DELIVERY_ACAI_MONTADO_HPP

#include "delivery/contador_instancias.hpp"
#include "delivery/item_cardapio.hpp"
#include "delivery/personalizavel.hpp"

#include <cstddef>
#include <string>
#include <vector>

namespace delivery {

class AcaiMontado final : public ItemCardapio,
                          public Personalizavel,
                          public ContadorInstancias<AcaiMontado> {
private:
    int volume_ml_;
    std::vector<std::string> complementos_;

public:
    AcaiMontado(std::string nome, double preco_base, int volume_ml);

    void adicionar_complemento(const std::string& complemento) override;
    std::size_t quantidade_complementos() const noexcept override;

    double calcular_preco() const override;
    std::string descricao_detalhada() const override;
};

} // namespace delivery

#endif
