#include "delivery/acai_montado.hpp"
#include "delivery/apresentavel.hpp"
#include "delivery/carrinho.hpp"
#include "delivery/colecao.hpp"
#include "delivery/contrato.hpp"
#include "delivery/erros.hpp"
#include "delivery/item_cardapio.hpp"
#include "delivery/picole.hpp"

#include <iomanip>
#include <iostream>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace {

class PainelTerminal final : public delivery::Apresentavel {
public:
    void atualizar_exibicao(std::size_t total_itens, std::string_view status) override {
        std::cout << "[Terminal] Fila=" << total_itens << " | Status: " << status << "\n";
    }
};

} // namespace

int main() {
    using namespace delivery;
    std::cout << std::fixed << std::setprecision(2);

    std::cout << "=== 1. o acervo polimorfico ===\n";
    {
        std::vector<std::unique_ptr<ItemCardapio>> acervo;

        auto tigela1 = std::make_unique<AcaiMontado>("Tigela Açaí&Cia Tradicional", 13.00, 300);
        tigela1->adicionar_complemento("Granola");
        tigela1->adicionar_complemento("Banana");

        auto tigela2 = std::make_unique<AcaiMontado>("Tigela Açaí&Cia Especial", 18.00, 500);
        tigela2->adicionar_complemento("Leite em po");
        tigela2->adicionar_complemento("Morango");
        tigela2->adicionar_complemento("Pacoca");

        auto picole1 = std::make_unique<Picole>("Picolé Açaí&Cia Gourmet", 6.50, "Maracuja", true);

        acervo.push_back(std::move(tigela1));
        acervo.push_back(std::move(tigela2));
        acervo.push_back(std::move(picole1));

        for (const auto& item : acervo) {
            std::cout << item->resumo_pedido() << "\n";
        }
    }

    std::cout << "=== 2. os operadores ===\n";
    {
        Carrinho pedido;

        auto tigela = std::make_unique<AcaiMontado>("Tigela Açaí&Cia Cupuacu", 15.50, 400);
        tigela->adicionar_complemento("Castanha");

        auto picole = std::make_unique<Picole>("Picolé Açaí&Cia Fruta", 4.50, "Uva", false);

        pedido += std::move(tigela);
        pedido += std::move(picole);

        std::cout << pedido << "\n";
    }

    std::cout << "=== 3. os contadores ===\n";
    {
        AcaiMontado escopo1("Tigela Escopo 300ml", 13.00, 300);
        AcaiMontado escopo2("Tigela Escopo 500ml", 18.00, 500);

        std::cout << "dentro do escopo:\n";
        std::cout << "vivos=" << (AcaiMontado::vivos + Picole::vivos)
                  << " criados=" << (AcaiMontado::criados + Picole::criados) << "\n";
    }
    std::cout << "depois do escopo:\n";
    std::cout << "vivos=" << (AcaiMontado::vivos + Picole::vivos) << "\n";

    std::cout << "=== 4. os templates ===\n";
    {
        PainelTerminal painel;
        Colecao<std::unique_ptr<ItemCardapio>> fila_preparo;
        fila_preparo.adicionar(std::make_unique<AcaiMontado>("Tigela Express 300ml", 13.00, 300));
        fila_preparo.adicionar(std::make_unique<Picole>("Picolé Cremoso", 5.50, "Coco", true));
        painel.atualizar_exibicao(fila_preparo.size(), "Fila carregada no terminal");

        Colecao<std::string> log_operacoes;
        log_operacoes.adicionar("Abertura do caixa Acai&Cia");
        log_operacoes.adicionar("Cupom ACAI10 habilitado no sistema");

        std::cout << "Fila de preparo (" << fila_preparo.size() << " itens):\n";
        std::cout << fila_preparo.resumoItens();

        std::cout << "Log operacional (" << log_operacoes.size() << " registros):\n";
        std::cout << log_operacoes.resumoItens();

        std::cout << "Contadores CRTP separados dentro do escopo:\n";
        std::cout << "AcaiMontado -> vivos=" << AcaiMontado::vivos
                  << " criados=" << AcaiMontado::criados << "\n";
        std::cout << "Picole -> vivos=" << Picole::vivos
                  << " criados=" << Picole::criados << "\n";
    }

    std::cout << "=== 5. os erros ===\n";
    {
        auto res_ok = interpretarPedidoAcai("Tigela Prime", 400, 16.00, {"Granola", "Mel"});
        if (const auto* tigela = std::get_if<std::unique_ptr<AcaiMontado>>(&res_ok)) {
            std::cout << "E3 (valida): " << (*tigela)->resumo_pedido() << "\n";
        }

        auto res_err1 = interpretarPedidoAcai("", 300, 13.00, {"Banana"});
        std::cout << "E3 (recusa 1): " << descrever(std::get<MotivoRecusaPedido>(res_err1)) << "\n";

        auto res_err2 = interpretarPedidoAcai("Tigela Giga", 1500, 30.00, {"Granola"});
        std::cout << "E3 (recusa 2): " << descrever(std::get<MotivoRecusaPedido>(res_err2)) << "\n";

        auto res_err3 = interpretarPedidoAcai("Tigela Lotada", 500, 18.00, {"A", "B", "C", "D", "E", "F"});
        std::cout << "E3 (recusa 3): " << descrever(std::get<MotivoRecusaPedido>(res_err3)) << "\n";

        auto cupom_valido = buscarDescontoCupom("ACAI10");
        auto cupom_inexistente = buscarDescontoCupom("CUPOM_FALSO");
        std::cout << "E2 (cupom ACAI10): " << (cupom_valido ? "encontrado" : "ausente") << "\n";
        std::cout << "E2 (cupom inexistente): " << (cupom_inexistente ? "encontrado" : "nullopt") << "\n";

        auto promessa_interpretar = interpretarPedidoAcai("Tigela Mini", 50, 10.00, {"Pacoca"});
        if (const auto* motivo = std::get_if<MotivoRecusaPedido>(&promessa_interpretar)) {
            std::cout << "E4 interpretar (responde): " << descrever(*motivo) << "\n";
        }

        try {
            auto tigela = exigirPedidoAcai("Tigela Mini", 50, 10.00, {"Pacoca"});
            std::cout << tigela->resumo_pedido() << "\n";
        } catch (const ErroPedidoInvalido& ex) {
            std::cout << "E4 exigir (lanca excecao): " << ex.what()
                      << " [codigo=" << ex.codigoMotivo()
                      << ", valor=" << ex.dadoInformado() << "]\n";
        }
    }

    std::cout << "vivos=" << (AcaiMontado::vivos + Picole::vivos) << "\n";
    return 0;
}
