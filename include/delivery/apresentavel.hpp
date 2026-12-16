#ifndef DELIVERY_APRESENTAVEL_HPP
#define DELIVERY_APRESENTAVEL_HPP

#include <cstddef>
#include <string_view>

namespace delivery {

class Apresentavel {
public:
    virtual ~Apresentavel() = default;

    virtual void atualizar_exibicao(std::size_t total_itens, std::string_view status) = 0;
};

} // namespace delivery

#endif
