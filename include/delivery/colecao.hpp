#ifndef DELIVERY_COLECAO_HPP
#define DELIVERY_COLECAO_HPP

#include <cstddef>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace delivery {

template <typename T>
class Colecao : private std::vector<T> {
    static_assert(!std::is_reference_v<T>,
                  "Colecao<T> exige tipo armazenavel por valor ou ponteiro inteligente, nunca referencia.");
    static_assert(!std::is_arithmetic_v<T>,
                  "Colecao<T> do dominio Acai&Cia nao armazena numeros primitivos soltos; use itens ou registros textuais.");

    using Base = std::vector<T>;

public:
    using Base::begin;
    using Base::empty;
    using Base::end;
    using Base::size;

    Colecao() = default;

    void adicionar(T item) {
        this->push_back(std::move(item));
    }

    const T& em(std::size_t indice) const {
        if (indice >= this->size()) {
            throw std::out_of_range("Indice fora dos limites da Colecao<T>.");
        }
        return (*this)[indice];
    }

    std::string resumoItens() const {
        std::ostringstream oss;
        for (const auto& item : *this) {
            if constexpr (std::is_pointer_v<T> || requires_deref<T>::value) {
                oss << "- " << item->resumo_pedido() << "\n";
            } else {
                oss << "- Registro: " << item << "\n";
            }
        }
        return oss.str();
    }

private:
    template <typename U, typename = void>
    struct requires_deref : std::false_type {};

    template <typename U>
    struct requires_deref<U, std::void_t<decltype(*std::declval<U>())>> : std::true_type {};
};

} // namespace delivery

#endif
