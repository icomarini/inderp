#ifndef _UNIFORM_AXIS_HPP_INCLUDED_
#define _UNIFORM_AXIS_HPP_INCLUDED_

#include <cassert>
#include <cmath>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <cstdint>

namespace inderp
{
template<typename _Coordinate, bool periodic = false>
class UniformAxis
{
public:
    using Coordinate   = _Coordinate;
    using Differential = decltype(Coordinate {} - Coordinate {});
    using Index        = std::int64_t;

    constexpr UniformAxis(const Coordinate& i_start, const Differential& i_step, const Index& i_size)
        : m_start { i_start }
        , m_step { i_step }
        , m_size { i_size }
    {
        // assert(i_step > 0.0);
        assert(i_size > 0);
    }

    constexpr Coordinate at(const Index& i_index) const
    {
        return m_start + static_cast<Differential>(i_index) * m_step;
    }

    constexpr Index size() const
    {
        return m_size;
    }

    constexpr Coordinate start() const
    {
        return m_start;
    }

    constexpr Coordinate stop() const
    {
        return at(m_size - 1);
    }

    constexpr Differential step(const Index&) const
    {
        return m_step;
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
        const auto coordinate = [&]()
        {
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

        const auto index = [&]()
        {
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

            const auto index = static_cast<Index>((coordinate - m_start) / m_step);
            assert(0 <= index && index < size() - 1);
            return index;
        }();

        return std::make_pair(index, coordinate);
    }

    template<int subSize>
    constexpr auto subAxis(const Index& i_startIndex) const
    {
        assert(0 <= i_startIndex && i_startIndex + subSize <= size());
        return UniformAxis(at(i_startIndex), m_step, subSize);
    }

    class Iterator
    {
    public:
        Iterator(const Index i_index, const UniformAxis& i_axis)
            : m_index(i_index)
            , m_axis(i_axis)
        {
            if (m_index < 0 || m_index > m_axis.size())
            {
                throw std::runtime_error("Index " + std::to_string(m_index) + " is not contained in range [" +
                                         std::to_string(0) + ", " + std::to_string(m_axis.size()) + ")");
            }
        }
        Iterator operator++()
        {
            ++m_index;
            return *this;
        }
        bool operator!=(const Iterator& i_other) const
        {
            return m_index != i_other.m_index;
        }
        Coordinate operator*() const
        {
            return m_axis.at(m_index);
        }

    private:
        Index              m_index;
        const UniformAxis& m_axis;
    };

    auto begin() const
    {
        return Iterator(0, *this);
    }

    auto end() const
    {
        return Iterator(size(), *this);
    }

private:
    Coordinate   m_start;
    Differential m_step;
    Index        m_size;
};
}  // namespace inderp

#endif
