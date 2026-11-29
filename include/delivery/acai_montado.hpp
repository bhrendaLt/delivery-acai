#ifndef DELIVERY_ACAI_MONTADO_HPP
#define DELIVERY_ACAI_MONTADO_HPP

#include "delivery/item_cardapio.hpp"
#include "delivery/personalizavel.hpp"

#include <cstddef>
#include <string>
#include <vector>

namespace delivery {

class AcaiMontado final : public ItemCardapio, public Personalizavel {
private:
    int volume_ml_;
    double preco_por_complemento_;
    std::vector<std::string> complementos_;

    static int vivos_;
    static int criados_;

public:
    AcaiMontado(std::string nome, double preco_base, int volume_ml, double preco_por_complemento);
    ~AcaiMontado() override;

    double calcular_preco() const override;
    std::string descricao_detalhada() const override;

    void adicionar_complemento(const std::string& complemento) override;
    std::size_t quantidade_complementos() const noexcept override;

    static int vivos() noexcept;
    static int criados() noexcept;
};

} // namespace delivery

#endif