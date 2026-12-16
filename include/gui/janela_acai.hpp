#ifndef GUI_JANELA_ACAI_HPP
#define GUI_JANELA_ACAI_HPP

#include "delivery/apresentavel.hpp"
#include "delivery/colecao.hpp"
#include "delivery/item_cardapio.hpp"

#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <QWidget>

#include <cstddef>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace gui {

class JanelaAcai final : public QWidget, public delivery::Apresentavel {
    Q_OBJECT

public:
    explicit JanelaAcai(QWidget* parent = nullptr);

    void atualizar_exibicao(std::size_t total_itens, std::string_view status) override;

private slots:
    void aoAdicionarValidado();
    void aoExigirEstrito();
    void aoAdicionarPicoleRapido();

private:
    std::vector<std::string> lerComplementos() const;
    void sincronizarListaComColecao();

    delivery::Colecao<std::unique_ptr<delivery::ItemCardapio>> fila_preparo_;

    QLineEdit* campo_nome_;
    QLineEdit* campo_volume_;
    QLineEdit* campo_complementos_;
    QPushButton* botao_validar_;
    QPushButton* botao_exigir_;
    QPushButton* botao_picole_;
    QListWidget* lista_pedidos_;
    QLabel* label_status_;
    QLabel* label_resumo_;
};

} // namespace gui

#endif
