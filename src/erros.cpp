#include "delivery/erros.hpp"

#include <utility>

namespace delivery {

ErroDelivery::ErroDelivery(const std::string& mensagem)
    : std::runtime_error(mensagem) {}

ErroPedidoInvalido::ErroPedidoInvalido(const std::string& mensagem, int codigo_motivo, int dado_informado)
    : ErroDelivery(mensagem),
      codigo_motivo_(codigo_motivo),
      dado_informado_(dado_informado) {}

int ErroPedidoInvalido::codigoMotivo() const noexcept {
    return codigo_motivo_;
}

int ErroPedidoInvalido::dadoInformado() const noexcept {
    return dado_informado_;
}

ErroIndisponibilidade::ErroIndisponibilidade(const std::string& mensagem, int codigo_recurso)
    : ErroDelivery(mensagem),
      codigo_recurso_(codigo_recurso) {}

int ErroIndisponibilidade::codigoRecurso() const noexcept {
    return codigo_recurso_;
}

std::optional<double> buscarDescontoCupom(std::string_view codigo) {
    if (codigo == "ACAI10") {
        return 0.10;
    }
    if (codigo == "UFPB15") {
        return 0.15;
    }
    return std::nullopt;
}

std::string_view descrever(MotivoRecusaPedido motivo) noexcept {
    switch (motivo) {
        case MotivoRecusaPedido::NomeVazio:
            return "nome da tigela nao pode ser vazio";
        case MotivoRecusaPedido::VolumeInvalido:
            return "volume da tigela deve ser entre 200ml e 1000ml";
        case MotivoRecusaPedido::PrecoNaoPositivo:
            return "preco base da tigela deve ser maior que zero";
        case MotivoRecusaPedido::ExcessoComplementos:
            return "tigela permite no maximo 5 complementos";
    }
    return "motivo desconhecido";
}

std::variant<std::unique_ptr<AcaiMontado>, MotivoRecusaPedido> interpretarPedidoAcai(
    std::string nome,
    int volume_ml,
    double preco_base,
    const std::vector<std::string>& complementos) {
    if (nome.empty()) {
        return MotivoRecusaPedido::NomeVazio;
    }
    if (volume_ml < 200 || volume_ml > 1000) {
        return MotivoRecusaPedido::VolumeInvalido;
    }
    if (preco_base <= 0.0) {
        return MotivoRecusaPedido::PrecoNaoPositivo;
    }
    if (complementos.size() > 5) {
        return MotivoRecusaPedido::ExcessoComplementos;
    }

    auto tigela = std::make_unique<AcaiMontado>(std::move(nome), preco_base, volume_ml);
    for (const auto& comp : complementos) {
        tigela->adicionar_complemento(comp);
    }
    return tigela;
}

std::unique_ptr<AcaiMontado> exigirPedidoAcai(
    std::string nome,
    int volume_ml,
    double preco_base,
    const std::vector<std::string>& complementos) {
    auto resultado = interpretarPedidoAcai(std::move(nome), volume_ml, preco_base, complementos);
    if (auto* tigela = std::get_if<std::unique_ptr<AcaiMontado>>(&resultado)) {
        return std::move(*tigela);
    }

    const auto motivo = std::get<MotivoRecusaPedido>(resultado);
    const int dado = (motivo == MotivoRecusaPedido::VolumeInvalido)
                         ? volume_ml
                         : static_cast<int>(complementos.size());

    throw ErroPedidoInvalido(
        std::string("Pedido recusado: ") + std::string(descrever(motivo)),
        static_cast<int>(motivo),
        dado);
}

} // namespace delivery
