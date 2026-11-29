#include "delivery/acai_montado.hpp"
#include "delivery/carrinho.hpp"
#include "delivery/contrato.hpp"
#include "delivery/item_cardapio.hpp"
#include "delivery/picole.hpp"

#include <iostream>
#include <memory>
#include <vector>

int main() {
    auto total_vivos = []() {
        return delivery::AcaiMontado::vivos() + delivery::Picole::vivos();
    };
    auto total_criados = []() {
        return delivery::AcaiMontado::criados() + delivery::Picole::criados();
    };

    std::cout << "=== 1. o acervo polimorfico ===\n";
    {
        std::vector<std::unique_ptr<delivery::ItemCardapio>> acervo;

        auto acai1 = std::make_unique<delivery::AcaiMontado>("Tigela Açaí&Cia Tradicional", 14.00, 300, 2.00);
        acai1->adicionar_complemento("Granola");
        acai1->adicionar_complemento("Banana");

        auto acai2 = std::make_unique<delivery::AcaiMontado>("Tigela Açaí&Cia Especial", 18.00, 500, 2.50);
        acai2->adicionar_complemento("Leite em po");
        acai2->adicionar_complemento("Morango");
        acai2->adicionar_complemento("Pacoca");

        auto picole1 = std::make_unique<delivery::Picole>("Picolé Açaí&Cia Gourmet", 6.00, "Maracuja", true);

        acervo.push_back(std::move(acai1));
        acervo.push_back(std::move(acai2));
        acervo.push_back(std::move(picole1));

        for (const auto& item : acervo) {
            std::cout << item->resumo_pedido() << "\n";
        }
    }

    std::cout << "=== 2. os operadores ===\n";
    {
        delivery::Carrinho carrinho;

        auto acai = std::make_unique<delivery::AcaiMontado>("Tigela Açaí&Cia Cupuacu", 16.00, 400, 2.00);
        acai->adicionar_complemento("Castanha");

        auto picole = std::make_unique<delivery::Picole>("Picolé Açaí&Cia Fruta", 4.50, "Uva", false);

        carrinho += std::move(acai);
        carrinho += std::move(picole);

        std::cout << carrinho << "\n";
    }

    std::cout << "=== 3. os contadores ===\n";
    {
        delivery::Carrinho pedido_escopo;
        pedido_escopo += std::make_unique<delivery::AcaiMontado>("Tigela Açaí&Cia Kids", 12.00, 200, 1.50);
        pedido_escopo += std::make_unique<delivery::Picole>("Picolé Açaí&Cia Cremoso", 5.50, "Coco", true);

        std::cout << "dentro do escopo:\n";
        std::cout << "vivos=" << total_vivos() << " criados=" << total_criados() << "\n";
    }

    std::cout << "depois do escopo:\n";
    std::cout << "vivos=" << total_vivos() << "\n";

    return 0;
}