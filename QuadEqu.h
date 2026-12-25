//
// Created by hrtus on 21. 12. 2026.
//

#ifndef QUADRATICEQUATIONLIBRARY_QUADEQU_H
#define QUADRATICEQUATIONLIBRARY_QUADEQU_H

#include <concepts>
#include <stdexcept>
#include <cmath>
#include <vector>
#include <type_traits>
#include <limits>

namespace quad
{
    template<typename T>
    requires std::integral<T> || std::floating_point<T>
    class QuadEqu
    {
    public:
        using RootType = std::conditional_t<std::floating_point<T>, T, double>;

        QuadEqu(T a, T b, T c) : m_a(a), m_b(b), m_c(c)
        {
            if (m_a == T{0})
            {
                throw std::invalid_argument("Koeficient 'a' nemoze byt 0.");
            }
        }

        ~QuadEqu() = default;

        [[nodiscard]] std::vector<RootType> solve() const;
        [[nodiscard]] RootType discriminant() const;

    private:
        T m_a, m_b, m_c;
    };

    template<typename T>
    requires std::integral<T> || std::floating_point<T>
    QuadEqu<T>::RootType QuadEqu<T>::discriminant() const
    {
        const auto a = static_cast<RootType>(m_a);
        const auto b = static_cast<RootType>(m_b);
        const auto c = static_cast<RootType>(m_c);

        return (b * b) - (static_cast<RootType>(4) * a * c);
    }

    template<typename T>
    requires std::integral<T> || std::floating_point<T>
    std::vector<typename QuadEqu<T>::RootType> QuadEqu<T>::solve() const
    {
        const RootType d = discriminant();
        const RootType a = static_cast<RootType>(m_a);
        const RootType b = static_cast<RootType>(m_b);

        constexpr RootType epsilon = std::numeric_limits<RootType>::epsilon() * 100;

        if (d < -epsilon)
        {
            throw std::domain_error("Rovnica nema realne korene (diskriminant je zaporny).");
        }


        if (std::abs(d) <= epsilon)
        {
            return { -b / (static_cast<RootType>(2) * a) };
        }

        const RootType sqrt_d = std::sqrt(d);
        return {
            (-b + sqrt_d) / (static_cast<RootType>(2) * a),
            (-b - sqrt_d) / (static_cast<RootType>(2) * a)
        };
    }

    template<typename A, typename B, typename C>
    QuadEqu(A, B, C) -> QuadEqu<std::common_type_t<A, B, C>>;

} // namespace quad

#endif // QUADRATICEQUATIONLIBRARY_QUADEQU_H
