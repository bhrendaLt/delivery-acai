#include "delivery/acai_montado.hpp"

#include <sstream>
#include <utility>

namespace delivery {

AcaiMontado::AcaiMontado(std::string nome, double preco_base, int volume_ml)
    : ItemCardapio(std::move(nome), preco_base),
      volume_ml_(volume_ml) {}

void AcaiMontado::adicionar_complemento(const std::string& complemento) {
    complementos_.push_back(complemento);
}

std::size_t AcaiMontado::quantidade_complementos() const noexcept {
    return complementos_.size();
}

double AcaiMontado::calcular_preco() const {
    return preco_base() + static_cast<double>(complementos_.size()) * 2.50;
}

std::string AcaiMontado::descricao_detalhada() const {
    std::ostringstream oss;
    oss << "Tigela " << volume_ml_ << "ml";
    if (!complementos_.empty()) {
        oss << " (";
        for (std::size_t i = 0; i < complementos_.size(); ++i) {
            if (i > 0) {
                oss << ", ";
            }
            oss << complementos_[i];
        }
        oss << ")";
    }
    return oss.str();
}

} // namespace delivery
