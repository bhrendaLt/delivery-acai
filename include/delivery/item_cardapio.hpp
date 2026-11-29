#ifndef DELIVERY_ITEM_CARDAPIO_HPP
#define DELIVERY_ITEM_CARDAPIO_HPP

#include <ostream>
#include <string>

namespace delivery {

class ItemCardapio {
private:
    std::string nome_;
    double preco_base_;

protected:
    double preco_base() const noexcept;

public:
    ItemCardapio(std::string nome, double preco_base);
    virtual ~ItemCardapio() = default;

    ItemCardapio(const ItemCardapio&) = delete;
    ItemCardapio& operator=(const ItemCardapio&) = delete;

    const std::string& nome() const noexcept;

    // R11: metodo nao-virtual que monta a moldura chamando as puras
    std::string resumo_pedido() const;

    // R5: funcoes puramente virtuais
    virtual double calcular_preco() const = 0;
    virtual std::string descricao_detalhada() const = 0;
};

// R12: operator<< livre obrigatorio
std::ostream& operator<<(std::ostream& os, const ItemCardapio& item);

} // namespace delivery

#endif