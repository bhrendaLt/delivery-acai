#ifndef DELIVERY_CONTADOR_INSTANCIAS_HPP
#define DELIVERY_CONTADOR_INSTANCIAS_HPP

namespace delivery {

template <typename T>
class ContadorInstancias {
public:
    inline static int vivos = 0;
    inline static int criados = 0;

protected:
    ContadorInstancias() noexcept {
        ++vivos;
        ++criados;
    }

    ContadorInstancias(const ContadorInstancias&) noexcept {
        ++vivos;
        ++criados;
    }

    ContadorInstancias(ContadorInstancias&&) noexcept {
        ++vivos;
        ++criados;
    }

    ContadorInstancias& operator=(const ContadorInstancias&) noexcept = default;
    ContadorInstancias& operator=(ContadorInstancias&&) noexcept = default;

    ~ContadorInstancias() noexcept {
        --vivos;
    }
};

} // namespace delivery

#endif
