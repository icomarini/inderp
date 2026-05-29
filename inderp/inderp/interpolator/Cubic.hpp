#ifndef _CUBIC_HPP_INCLUDED_
#define _CUBIC_HPP_INCLUDED_

#include "inderp/UniformAxis.hpp"

#include <array>
#include <cassert>

namespace inderp
{
class Cubic
{
public:
    static constexpr UniformAxis referenceIndexAxis { -1, 1, 4 };

    Cubic() = default;

    template<typename Axis, typename Value>
    Cubic(const Axis& i_axis, const Value* const i_values)
        : m_coefficients { computeCoefficients(i_axis, i_values) }
    {
    }

    template<typename Coordinate>
    constexpr auto interpolate(const Coordinate& i_coordinate) const
    {
        assert(0 <= i_coordinate && i_coordinate <= 1.0);
        return m_coefficients.at(0) +
               i_coordinate *
                   (m_coefficients.at(1) + i_coordinate * (m_coefficients.at(2) + m_coefficients.at(3) * i_coordinate));
    }

    static std::string name()
    {
        return "Cubic";
    }

private:
    template<typename Axis, typename Value>
    std::array<double, 4> computeCoefficients(const Axis& i_axis, const Value* const i_values)
    {
        assert(i_axis.size() == 4);
        const auto x0 = i_axis.at(0);
        const auto x1 = i_axis.at(1);
        const auto x2 = i_axis.at(2);
        const auto x3 = i_axis.at(3);

        const auto y0 = i_values[0];
        const auto y1 = i_values[1];
        const auto y2 = i_values[2];
        const auto y3 = i_values[3];

        const auto scale = x2 - x1;

        // compute derivatives at 1 and 2
        const auto catmullRomSpline = [](const auto x0, const auto x1, const auto y0, const auto y1) {
            return (y1 - y0) / (x1 - x0);
        };

        const auto m1 = catmullRomSpline(x0, x2, y0, y2) * scale;
        const auto m2 = catmullRomSpline(x1, x3, y1, y3) * scale;

        // compute polynomial coefficients
        const auto c0 = y1;
        const auto c1 = m1;
        const auto c2 = -3 * y1 + 3 * y2 - 2 * m1 - m2;
        const auto c3 = 2 * y1 + m1 - 2 * y2 + m2;

        return { c0, c1, c2, c3 };
    }

public:
    std::array<double, 4> m_coefficients;
};


}  // namespace inderp

#endif
