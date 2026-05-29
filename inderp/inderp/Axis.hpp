#ifndef _AXIS_HPP_INCLUDED_
#define _AXIS_HPP_INCLUDED_

#include <cassert>
#include <cmath>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <cstdint>

namespace inderp
{
template<typename Container, bool periodic = false>
class Axis
{
public:
    using Coordinate   = typename Container::value_type;
    using Differential = decltype(Coordinate {} - Coordinate {});
    using Index        = std::int64_t;

    constexpr Axis(const Container& i_coordinates)
        : m_coordinates { i_coordinates }
    {
    }

    constexpr Coordinate at(const Index& i_index) const
    {
        return m_coordinates.at(i_index);
    }
 
    constexpr Index size() const
    {
        return m_coordinates.size();
    }

    constexpr Coordinate start() const
    {
        return m_coordinates.at(0);
    }

    constexpr Coordinate stop() const
    {
        return m_coordinates.at(m_coordinates.size() - 1);
    }

    constexpr Differential step(const Index& i_index) const
    {
        return m_coordinates.at(i_index + 1) - m_coordinates.at(i_index);
    }

    constexpr Differential length() const
    {
        return stop() - start();
    }

    constexpr bool contains(const Coordinate& i_coordinate) const
    {
        return start() <= i_coordinate && i_coordinate <= stop();
    }

    constexpr std::pair<Index, Coordinate> find(const Coordinate& i_coordinate) const
    {
        const auto coordinate = [&]() {
            if constexpr (periodic)
            {
                return std::fmod(i_coordinate - start(), length()) + start();
            }
            else
            {
                if (!contains(i_coordinate))
                {
                    throw std::runtime_error("Coordinate " + std::to_string(i_coordinate) +
                                             " is not contained in axis [" + std::to_string(start()) + ", " +
                                             std::to_string(stop()) + "]");
                }
                return i_coordinate;
            }
        }();

        const auto index = [&]() {
            if (size() == 1)
            {
                // avoid 0 division later on
                return Index {};
            }

            if (coordinate == stop())
            {
                // last interval is closed
                return size() - 2;
            }

            const auto lowerBound = std::lower_bound(m_coordinates.begin(), m_coordinates.end(), coordinate);
            const auto index      = std::distance(m_coordinates.begin(), lowerBound - 1);
            assert(0 <= index && index < size() - 1);
            return index;
        }();

        return std::make_pair(index, coordinate);
    }

    template<int subSize>
    constexpr Axis<std::array<Coordinate, subSize>, false> subAxis(const Index& i_startIndex) const
    {
        assert(0 <= i_startIndex && i_startIndex + subSize <= size());
        std::array<Coordinate, subSize> subCoordinates;
        for (int index = 0; index < subSize; ++index)
        {
            subCoordinates[index] = m_coordinates.at(i_startIndex + index);
        }

        return Axis<std::array<Coordinate, subSize>, false>(subCoordinates);
    }

    auto begin() const
    {
        return m_coordinates.cbegin();
    }

    auto end() const
    {
        return m_coordinates.cend();
    }

private:
    Container m_coordinates;
};


}  // namespace inderp

#endif
