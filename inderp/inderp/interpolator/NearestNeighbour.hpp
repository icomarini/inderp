#ifndef _NEAREST_NEIGHBOUR_HPP_INCLUDED_
#define _NEAREST_NEIGHBOUR_HPP_INCLUDED_

#include "inderp/UniformAxis.hpp"

#include <array>
#include <cassert>

namespace inderp
{
class NearestNeighbour
{
public:
    static constexpr UniformAxis referenceIndexAxis { 0, 1, 2 };

    NearestNeighbour() = default;

    template<typename Axis, typename Value>
    NearestNeighbour(const Axis&, const Value* const i_values)
        : m_coefficients { i_values[0], i_values[1] }
    {
    }

    template<typename Coordinate>
    constexpr auto interpolate(const Coordinate& i_coordinate) const
    {
        assert(0 <= i_coordinate && i_coordinate <= 1.0);
        return i_coordinate < 0.5 ? m_coefficients.at(0) : m_coefficients.at(1);
    }

    static std::string name()
    {
        return "NearestNeighbour";
    }

public:
    std::array<double, 2> m_coefficients;
};


}  // namespace inderp

#endif
