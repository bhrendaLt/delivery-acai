#include "delivery/picole.hpp"

#include <utility>

namespace delivery {

int Picole::vivos_ = 0;
int Picole::criados_ = 0;

Picole::Picole(std::string nome, double preco_base, std::string sabor, bool cobertura_chocolate)
    : ItemCardapio(std::move(nome), preco_base),
      sabor_(std::move(sabor)),
      cobertura_chocolate_(cobertura_chocolate) {
    ++vivos_;
    ++criados_;
}

Picole::~Picole() {
    --vivos_;
}

double Picole::calcular_preco() const {
    return preco_base() + (cobertura_chocolate_ ? 2.50 : 0.0);
}

std::string Picole::descricao_detalhada() const {
    return "Picole sabor " + sabor_ + (cobertura_chocolate_ ? " com cobertura de chocolate" : " tradicional");
}

int Picole::vivos() noexcept {
    return vivos_;
}

int Picole::criados() noexcept {
    return criados_;
}

} // namespace delivery