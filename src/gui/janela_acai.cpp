#include "gui/janela_acai.hpp"

#include "delivery/acai_montado.hpp"
#include "delivery/erros.hpp"
#include "delivery/picole.hpp"

#include <QHBoxLayout>
#include <QMessageBox>
#include <QString>
#include <QVBoxLayout>

#include <sstream>
#include <utility>
#include <variant>

namespace gui {

JanelaAcai::JanelaAcai(QWidget* parent)
    : QWidget(parent),
      campo_nome_(new QLineEdit(this)),
      campo_volume_(new QLineEdit(this)),
      campo_complementos_(new QLineEdit(this)),
      botao_validar_(new QPushButton("Adicionar (Validar Status)", this)),
      botao_exigir_(new QPushButton("Exigir Pedido (Modo Estrito)", this)),
      botao_picole_(new QPushButton("Adicionar Picolé Pronta-Entrega", this)),
      lista_pedidos_(new QListWidget(this)),
      label_status_(new QLabel("Status: pronto para registrar pedidos Açaí&Cia.", this)),
      label_resumo_(new QLabel("Fila de preparo: 0 itens", this)) {
    setWindowTitle("Açaí&Cia — Frente de Caixa (Qt 6)");
    resize(640, 440);

    campo_nome_->setPlaceholderText("Nome da tigela (ex.: Tigela Prime)");
    campo_volume_->setPlaceholderText("Volume em ml (200 a 1000)");
    campo_volume_->setText("300");
    campo_complementos_->setPlaceholderText("Complementos separados por vírgula (ex.: Granola, Banana)");

    auto* layout_principal = new QVBoxLayout(this);

    auto* linha_campos = new QHBoxLayout();
    linha_campos->addWidget(new QLabel("Tigela:", this));
    linha_campos->addWidget(campo_nome_, 2);
    linha_campos->addWidget(new QLabel("Volume (ml):", this));
    linha_campos->addWidget(campo_volume_, 1);
    layout_principal->addLayout(linha_campos);

    auto* linha_complementos = new QHBoxLayout();
    linha_complementos->addWidget(new QLabel("Complementos:", this));
    linha_complementos->addWidget(campo_complementos_);
    layout_principal->addLayout(linha_complementos);

    auto* linha_botoes = new QHBoxLayout();
    linha_botoes->addWidget(botao_validar_);
    linha_botoes->addWidget(botao_exigir_);
    linha_botoes->addWidget(botao_picole_);
    layout_principal->addLayout(linha_botoes);

    layout_principal->addWidget(lista_pedidos_);

    auto* linha_rodape = new QHBoxLayout();
    linha_rodape->addWidget(label_status_, 3);
    linha_rodape->addWidget(label_resumo_, 1);
    layout_principal->addLayout(linha_rodape);

    connect(botao_validar_, &QPushButton::clicked, this, &JanelaAcai::aoAdicionarValidado);
    connect(botao_exigir_, &QPushButton::clicked, this, &JanelaAcai::aoExigirEstrito);
    connect(botao_picole_, &QPushButton::clicked, this, &JanelaAcai::aoAdicionarPicoleRapido);
    connect(campo_nome_, &QLineEdit::returnPressed, this, &JanelaAcai::aoAdicionarValidado);

    fila_preparo_.adicionar(std::make_unique<delivery::AcaiMontado>("Tigela Açaí&Cia Tradicional", 13.00, 300));
    sincronizarListaComColecao();
    atualizar_exibicao(fila_preparo_.size(), "Sistema iniciado com item padrão na fila.");
}

void JanelaAcai::atualizar_exibicao(std::size_t total_itens, std::string_view status) {
    label_status_->setText(QString::fromUtf8("Status: ") + QString::fromUtf8(status.data(), static_cast<int>(status.size())));
    label_resumo_->setText(
        QString("Fila: %1 | Açaís vivos: %2 | Picolés vivos: %3")
            .arg(total_itens)
            .arg(delivery::AcaiMontado::vivos)
            .arg(delivery::Picole::vivos));
}

std::vector<std::string> JanelaAcai::lerComplementos() const {
    std::vector<std::string> resultado;
    const std::string texto = campo_complementos_->text().toStdString();
    if (texto.empty()) {
        return resultado;
    }

    std::stringstream ss(texto);
    std::string parte;
    while (std::getline(ss, parte, ',')) {
        const auto inicio = parte.find_first_not_of(" \t");
        if (inicio == std::string::npos) {
            continue;
        }
        const auto fim = parte.find_last_not_of(" \t");
        resultado.push_back(parte.substr(inicio, fim - inicio + 1));
    }
    return resultado;
}

void JanelaAcai::sincronizarListaComColecao() {
    lista_pedidos_->clear();
    for (std::size_t i = 0; i < fila_preparo_.size(); ++i) {
        const std::string linha = fila_preparo_.em(i)->resumo_pedido();
        lista_pedidos_->addItem(QString::fromStdString(linha));
    }
}

void JanelaAcai::aoAdicionarValidado() {
    const std::string nome = campo_nome_->text().trimmed().toStdString();
    bool ok_volume = false;
    const int volume = campo_volume_->text().trimmed().toInt(&ok_volume);
    const int volume_final = ok_volume ? volume : -1;
    const auto complementos = lerComplementos();

    auto resultado = delivery::interpretarPedidoAcai(nome, volume_final, 14.00, complementos);
    if (auto* tigela = std::get_if<std::unique_ptr<delivery::AcaiMontado>>(&resultado)) {
        fila_preparo_.adicionar(std::move(*tigela));
        sincronizarListaComColecao();
        campo_nome_->clear();
        campo_complementos_->clear();
        atualizar_exibicao(fila_preparo_.size(), "Tigela adicionada à fila com sucesso.");
        return;
    }

    const auto motivo = std::get<delivery::MotivoRecusaPedido>(resultado);
    atualizar_exibicao(fila_preparo_.size(), delivery::descrever(motivo));
}

void JanelaAcai::aoExigirEstrito() {
    const std::string nome = campo_nome_->text().trimmed().toStdString();
    bool ok_volume = false;
    const int volume = campo_volume_->text().trimmed().toInt(&ok_volume);
    const int volume_final = ok_volume ? volume : -1;
    const auto complementos = lerComplementos();

    try {
        auto tigela = delivery::exigirPedidoAcai(nome, volume_final, 14.00, complementos);
        fila_preparo_.adicionar(std::move(tigela));
        sincronizarListaComColecao();
        campo_nome_->clear();
        campo_complementos_->clear();
        atualizar_exibicao(fila_preparo_.size(), "Pedido exigido e aceito no modo estrito.");
    } catch (const delivery::ErroPedidoInvalido& ex) {
        atualizar_exibicao(fila_preparo_.size(), ex.what());
        const QString detalhes = QString("%1\n\nCódigo do motivo: %2\nDado informado: %3")
                                     .arg(QString::fromUtf8(ex.what()))
                                     .arg(ex.codigoMotivo())
                                     .arg(ex.dadoInformado());
        QMessageBox::warning(this, "Pedido Recusado — Açaí&Cia", detalhes);
    } catch (const delivery::ErroDelivery& ex) {
        atualizar_exibicao(fila_preparo_.size(), ex.what());
        QMessageBox::critical(this, "Erro de Operação — Açaí&Cia", QString::fromUtf8(ex.what()));
    }
}

void JanelaAcai::aoAdicionarPicoleRapido() {
    fila_preparo_.adicionar(std::make_unique<delivery::Picole>("Picolé Açaí&Cia Gourmet", 6.50, "Maracujá", true));
    sincronizarListaComColecao();
    atualizar_exibicao(fila_preparo_.size(), "Picolé gourmet adicionado à fila.");
}

} // namespace gui
