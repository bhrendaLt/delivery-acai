#include "delivery/acai_montado.hpp"

#include <sstream>
#include <utility>

namespace delivery {

int AcaiMontado::vivos_ = 0;
int AcaiMontado::criados_ = 0;

AcaiMontado::AcaiMontado(std::string nome, double preco_base, int volume_ml, double preco_por_complemento)
    : ItemCardapio(std::move(nome), preco_base),
      volume_ml_(volume_ml),
      preco_por_complemento_(preco_por_complemento) {
    ++vivos_;
    ++criados_;
}

AcaiMontado::~AcaiMontado() {
    --vivos_;
}

double AcaiMontado::calcular_preco() const {
    return preco_base() + (static_cast<double>(complementos_.size()) * preco_por_complemento_);
}

std::string AcaiMontado::descricao_detalhada() const {
    std::ostringstream oss;
    oss << "Tigela " << volume_ml_ << "ml (";
    if (complementos_.empty()) {
        oss << "sem adicionais";
    } else {
        for (std::size_t i = 0; i < complementos_.size(); ++i) {
            if (i > 0) {
                oss << ", ";
            }
            oss << complementos_[i];
        }
    }
    oss << ")";
    return oss.str();
}

void AcaiMontado::adicionar_complemento(const std::string& complemento) {
    complementos_.push_back(complemento);
}

std::size_t AcaiMontado::quantidade_complementos() const noexcept {
    return complementos_.size();
}

int AcaiMontado::vivos() noexcept {
    return vivos_;
}

int AcaiMontado::criados() noexcept {
    return criados_;
}

} // namespace delivery