#ifndef DELIVERY_ERROS_HPP
#define DELIVERY_ERROS_HPP

#include "delivery/acai_montado.hpp"

#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

namespace delivery {

class ErroDelivery : public std::runtime_error {
public:
    explicit ErroDelivery(const std::string& mensagem);
};

class ErroPedidoInvalido final : public ErroDelivery {
public:
    ErroPedidoInvalido(const std::string& mensagem, int codigo_motivo, int dado_informado);

    int codigoMotivo() const noexcept;
    int dadoInformado() const noexcept;

private:
    int codigo_motivo_;
    int dado_informado_;
};

class ErroIndisponibilidade final : public ErroDelivery {
public:
    ErroIndisponibilidade(const std::string& mensagem, int codigo_recurso);

    int codigoRecurso() const noexcept;

private:
    int codigo_recurso_;
};

std::optional<double> buscarDescontoCupom(std::string_view codigo);

enum class MotivoRecusaPedido {
    NomeVazio = 1,
    VolumeInvalido = 2,
    PrecoNaoPositivo = 3,
    ExcessoComplementos = 4
};

std::string_view descrever(MotivoRecusaPedido motivo) noexcept;

std::variant<std::unique_ptr<AcaiMontado>, MotivoRecusaPedido> interpretarPedidoAcai(
    std::string nome,
    int volume_ml,
    double preco_base,
    const std::vector<std::string>& complementos);

std::unique_ptr<AcaiMontado> exigirPedidoAcai(
    std::string nome,
    int volume_ml,
    double preco_base,
    const std::vector<std::string>& complementos);

} // namespace delivery

#endif
