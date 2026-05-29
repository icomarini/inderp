#ifndef _TENSOR_GRID_HPP_INCLUDED_
#define _TENSOR_GRID_HPP_INCLUDED_

#include "inderp/utils.hpp"

#include <stdexcept>
#include <string>
#include <cassert>

namespace inderp
{
template<typename... Axes>
class TensorGrid
{
public:
    static constexpr auto dimension = sizeof...(Axes);

    using Coordinates  = typename std::tuple<typename Axes::Coordinate...>;
    using LocalIndices = typename std::tuple<typename Axes::Index...>;
    using GlobalIndex  = std::size_t;

    class Iterator
    {
    public:
        Iterator(const GlobalIndex i_index, const TensorGrid& i_grid)
            : m_index(i_index)
            , m_grid(i_grid)
        {
            if (m_index < 0 || m_index > m_grid.globalSize())
            {
                throw std::runtime_error("Index " + std::to_string(m_index) + " is not contained in range [" +
                                         std::to_string(0) + ", " + std::to_string(m_grid.globalSize()) + ")");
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
        Coordinates operator*() const
        {
            return m_grid.at(m_index);
        }

    private:
        GlobalIndex       m_index;
        const TensorGrid& m_grid;
    };

    constexpr TensorGrid(const Axes&... i_axes)
        : m_axes { i_axes... }
    {
    }

    constexpr TensorGrid(const std::tuple<Axes...>& i_axes)
        : m_axes { i_axes }
    {
    }

    auto begin() const
    {
        return Iterator(0, *this);
    }

    auto end() const
    {
        return Iterator(globalSize(), *this);
    }

    constexpr GlobalIndex globalSize() const
    {
        GlobalIndex globalSize = 1;
        forEach<0, dimension>([&]<int dim>() { globalSize *= localSize<dim>(); });
        return globalSize;
    }

    constexpr LocalIndices localSizes() const
    {
        LocalIndices localSizes;
        forEach<0, dimension>([&]<int dim>() { std::get<dim>(localSizes) = localSize<dim>(); });
        return localSizes;
    }

    template<int dim>
    constexpr auto localSize() const
    {
        return axis<dim>().size();
    }

    constexpr GlobalIndex globalIndex(const LocalIndices& i_localIndices) const
    {
        GlobalIndex gloablIndex = 0;
        forEach<0, dimension>([&]<int dim>() {
            const auto localIndex = std::get<dim>(i_localIndices);
            assert(0 <= localIndex && localIndex < localSize<dim>());
            gloablIndex += localIndex * partialSize<dim>();
        });
        return gloablIndex;
    }

    template<int dim>
    constexpr auto& axis() const
    {
        return std::get<dim>(m_axes);
    }

    constexpr LocalIndices localIndices(const GlobalIndex& i_globalIndex) const
    {
        assert(0 <= i_globalIndex && i_globalIndex < globalSize());
        LocalIndices localIndices;
        forEach<0, dimension>(
            [&]<int dim>() { std::get<dim>(localIndices) = i_globalIndex / partialSize<dim>() % localSize<dim>(); });
        return localIndices;
    }

    constexpr Coordinates at(const GlobalIndex i_globalIndex) const
    {
        return at(localIndices(i_globalIndex));
    }

    constexpr Coordinates at(const LocalIndices& i_localIndices) const
    {
        Coordinates coordinates;
        forEach<0, dimension>(
            [&]<int dim>() { std::get<dim>(coordinates) = axis<dim>().at(std::get<dim>(i_localIndices)); });
        return coordinates;
    }

    constexpr std::pair<LocalIndices, Coordinates> find(const Coordinates& i_coordinates) const
    {
        std::pair<LocalIndices, Coordinates> indicesAndCoordinates;
        forEach<0, dimension>([&]<int dim>() {
            const auto indexAndCoordinate               = axis<dim>().find(std::get<dim>(i_coordinates));
            std::get<dim>(indicesAndCoordinates.first)  = indexAndCoordinate.first;
            std::get<dim>(indicesAndCoordinates.second) = indexAndCoordinate.second;
        });
        return indicesAndCoordinates;
    }

private:
    template<int dim>
    constexpr auto partialSize() const
    {
        if constexpr (dim < dimension - 1)
        {
            GlobalIndex product = 1;
            forEach<dim + 1, dimension>([&]<int i>() { product *= localSize<i>(); });
            return product;
        }
        else
        {
            return 1;
        }
    }

    std::tuple<Axes...> m_axes;
};
}  // namespace inderp


#include "inderp/UniformAxis.hpp"

namespace inderp
{
template<typename T>
using Array1 = std::array<T, 1>;

void test_TensorGrid()
{
    constexpr UniformAxis axis0(0.0, 0.1, 2);
    constexpr UniformAxis axis1(0.0, 0.1, 3);
    constexpr UniformAxis axis2(0.0, 0.1, 4);
    constexpr TensorGrid  grid(axis0, axis1, axis2);
    static_assert(grid.globalSize() == 24);
    static_assert(grid.localSizes() == std::make_tuple(2, 3, 4));

    static_assert(grid.at(0) == std::make_tuple(0.0, 0.0, 0.0));
    static_assert(grid.at(1) == std::make_tuple(0.0, 0.0, 0.1));
    static_assert(grid.at(2) == std::make_tuple(0.0, 0.0, 0.2));
    static_assert(grid.at(3) == std::make_tuple(0.0, 0.0, 0.30000000000000004));
    static_assert(grid.at(4) == std::make_tuple(0.0, 0.1, 0.0));
    static_assert(grid.at(5) == std::make_tuple(0.0, 0.1, 0.1));
    static_assert(grid.at(6) == std::make_tuple(0.0, 0.1, 0.2));
    static_assert(grid.at(7) == std::make_tuple(0.0, 0.1, 0.30000000000000004));
    static_assert(grid.at(8) == std::make_tuple(0.0, 0.2, 0.0));
    static_assert(grid.at(9) == std::make_tuple(0.0, 0.2, 0.1));
    static_assert(grid.at(10) == std::make_tuple(0.0, 0.2, 0.2));
    static_assert(grid.at(11) == std::make_tuple(0.0, 0.2, 0.30000000000000004));
    static_assert(grid.at(12) == std::make_tuple(0.1, 0.0, 0.0));
    static_assert(grid.at(13) == std::make_tuple(0.1, 0.0, 0.1));
    static_assert(grid.at(14) == std::make_tuple(0.1, 0.0, 0.2));
    static_assert(grid.at(15) == std::make_tuple(0.1, 0.0, 0.30000000000000004));
    static_assert(grid.at(16) == std::make_tuple(0.1, 0.1, 0.0));
    static_assert(grid.at(17) == std::make_tuple(0.1, 0.1, 0.1));
    static_assert(grid.at(18) == std::make_tuple(0.1, 0.1, 0.2));
    static_assert(grid.at(19) == std::make_tuple(0.1, 0.1, 0.30000000000000004));
    static_assert(grid.at(20) == std::make_tuple(0.1, 0.2, 0.0));
    static_assert(grid.at(21) == std::make_tuple(0.1, 0.2, 0.1));
    static_assert(grid.at(22) == std::make_tuple(0.1, 0.2, 0.2));
    static_assert(grid.at(23) == std::make_tuple(0.1, 0.2, 0.30000000000000004));

    static_assert(grid.at(0) == grid.at(std::make_tuple(0, 0, 0)));
    static_assert(grid.at(1) == grid.at(std::make_tuple(0, 0, 1)));
    static_assert(grid.at(2) == grid.at(std::make_tuple(0, 0, 2)));
    static_assert(grid.at(3) == grid.at(std::make_tuple(0, 0, 3)));
    static_assert(grid.at(4) == grid.at(std::make_tuple(0, 1, 0)));
    static_assert(grid.at(5) == grid.at(std::make_tuple(0, 1, 1)));
    static_assert(grid.at(6) == grid.at(std::make_tuple(0, 1, 2)));
    static_assert(grid.at(7) == grid.at(std::make_tuple(0, 1, 3)));
    static_assert(grid.at(8) == grid.at(std::make_tuple(0, 2, 0)));
    static_assert(grid.at(9) == grid.at(std::make_tuple(0, 2, 1)));
    static_assert(grid.at(10) == grid.at(std::make_tuple(0, 2, 2)));
    static_assert(grid.at(11) == grid.at(std::make_tuple(0, 2, 3)));
    static_assert(grid.at(12) == grid.at(std::make_tuple(1, 0, 0)));
    static_assert(grid.at(13) == grid.at(std::make_tuple(1, 0, 1)));
    static_assert(grid.at(14) == grid.at(std::make_tuple(1, 0, 2)));
    static_assert(grid.at(15) == grid.at(std::make_tuple(1, 0, 3)));
    static_assert(grid.at(16) == grid.at(std::make_tuple(1, 1, 0)));
    static_assert(grid.at(17) == grid.at(std::make_tuple(1, 1, 1)));
    static_assert(grid.at(18) == grid.at(std::make_tuple(1, 1, 2)));
    static_assert(grid.at(19) == grid.at(std::make_tuple(1, 1, 3)));
    static_assert(grid.at(20) == grid.at(std::make_tuple(1, 2, 0)));
    static_assert(grid.at(21) == grid.at(std::make_tuple(1, 2, 1)));
    static_assert(grid.at(22) == grid.at(std::make_tuple(1, 2, 2)));
    static_assert(grid.at(23) == grid.at(std::make_tuple(1, 2, 3)));

    static_assert(grid.find(std::make_tuple(0.05, 0.05, 0.05)).first == std::make_tuple(0, 0, 0));
    static_assert(grid.find(std::make_tuple(0.05, 0.05, 0.15)).first == std::make_tuple(0, 0, 1));
    static_assert(grid.find(std::make_tuple(0.05, 0.05, 0.25)).first == std::make_tuple(0, 0, 2));
    static_assert(grid.find(std::make_tuple(0.05, 0.15, 0.05)).first == std::make_tuple(0, 1, 0));
    static_assert(grid.find(std::make_tuple(0.05, 0.15, 0.15)).first == std::make_tuple(0, 1, 1));
    static_assert(grid.find(std::make_tuple(0.05, 0.15, 0.25)).first == std::make_tuple(0, 1, 2));
}
}  // namespace inderp

#endif
