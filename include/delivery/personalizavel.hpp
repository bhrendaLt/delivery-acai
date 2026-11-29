#ifndef DELIVERY_PERSONALIZAVEL_HPP
#define DELIVERY_PERSONALIZAVEL_HPP

#include <cstddef>
#include <string>

namespace delivery {

class Personalizavel {
public:
    virtual ~Personalizavel() = default;

    virtual void adicionar_complemento(const std::string& complemento) = 0;
    virtual std::size_t quantidade_complementos() const noexcept = 0;
};

} // namespace delivery

#endif