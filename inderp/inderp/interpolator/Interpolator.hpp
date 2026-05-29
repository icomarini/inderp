#ifndef _INTERPOLATOR_HPP_INCLUDED_
#define _INTERPOLATOR_HPP_INCLUDED_

#include "inderp/TensorGrid.hpp"

#include <algorithm>

namespace inderp
{
template<typename Grid, typename _Value, typename... Policies>
class Interpolator
{
public:
    static constexpr auto dimension = Grid::dimension;
    static_assert(sizeof...(Policies) == dimension);

    using LocalIndices = typename Grid::LocalIndices;
    using Coordinates  = typename Grid::Coordinates;
    using Value        = _Value;
    using Self         = Interpolator<Grid, Value, Policies...>;

    constexpr Interpolator(const Grid& i_grid, const Value* const i_values, const LocalIndices& i_localIndices,
                           const std::tuple<Policies...>& i_policies)
        : m_localGrid { makeLocalGrid(i_grid, i_localIndices) }
        , m_lastInterpolators { makeLastInterpolators(i_grid, i_values, i_localIndices, i_policies, m_localGrid) }
    {
    }

    constexpr Value evaluate(const Coordinates& i_coordinates) const
    {
        return evaluateImpl<0, 0>(i_coordinates);
    }

private:
    static constexpr TensorGrid referenceIndexGrid { Policies::Implementation::referenceIndexAxis... };

    template<int dim>
    using InterpolatorImpl = typename std::tuple_element_t<dim, std::tuple<Policies...>>::Implementation;

    template<int dim, int lastInterpolatorIndex>
    constexpr Value evaluateImpl(const Coordinates& i_coordinates) const
    {
        const auto& coordinate = std::get<dim>(i_coordinates);
        const auto& axis       = m_localGrid.template axis<dim>();

        // normalize
        constexpr auto index                = -referenceIndexGrid.template axis<dim>().start();
        const auto     normalizedCoordinate = (coordinate - axis.at(index)) / axis.step(index);

        if constexpr (dim == dimension - 1)
        {
            return std::get<lastInterpolatorIndex>(m_lastInterpolators).interpolate(normalizedCoordinate);
        }
        else
        {
            constexpr auto size   = referenceIndexGrid.template localSize<dim>();
            constexpr auto offset = lastInterpolatorIndex * size;

            std::array<Value, size> evaluations;
            forEach<0, size>([&]<int index>() {
                static_assert(index < size);
                std::get<index>(evaluations) = evaluateImpl<dim + 1, offset + index>(i_coordinates);
            });

            const InterpolatorImpl<dim> implementation(axis, evaluations.data());
            return implementation.interpolate(normalizedCoordinate);
        }
    }

    template<int dim = 0>
    static constexpr auto makeLocalAxes(const Grid& i_grid, const LocalIndices& i_localIndices)
    {
        constexpr auto size       = referenceIndexGrid.template localSize<dim>();
        constexpr auto startIndex = referenceIndexGrid.template axis<dim>().start();

        const auto subAxis =
            i_grid.template axis<dim>().template subAxis<size>(startIndex + std::get<dim>(i_localIndices));

        if constexpr (dim < dimension - 1)
        {
            return std::tuple_cat(std::make_tuple(subAxis), makeLocalAxes<dim + 1>(i_grid, i_localIndices));
        }
        else
        {
            return std::make_tuple(subAxis);
        }
    }

    static constexpr auto makeLocalGrid(const Grid& i_grid, const LocalIndices& i_localIndices)
    {
        return TensorGrid(makeLocalAxes(i_grid, i_localIndices));
    }

    using LocalGrid = std::result_of_t<decltype (&Self::makeLocalGrid)(const Grid&, const LocalIndices&)>;

    static constexpr auto numLastInterpolators =
        referenceIndexGrid.globalSize() / referenceIndexGrid.template localSize<dimension - 1>();

    using LastInterpolators = std::array<InterpolatorImpl<dimension - 1>, numLastInterpolators>;

    static constexpr auto makeLastInterpolators(const Grid& i_grid, const Value* const i_values,
                                                const LocalIndices&            i_localIndices,
                                                const std::tuple<Policies...>& i_policies, const LocalGrid& i_localGrid)
    {
        // give me a dollar for each nested forEach
        const auto& axis = i_localGrid.template axis<dimension - 1>();

        LastInterpolators lastInterpolators;
        forEach<0, numLastInterpolators>([&]<int lastInterpolatorIndex>() {
            constexpr auto numValues = referenceIndexGrid.template localSize<dimension - 1>();

            std::array<Value, numValues> values;
            forEach<0, numValues>([&]<int i>() {
                const auto& referenceIndices = referenceIndexGrid.at(lastInterpolatorIndex * axis.size() + i);

                LocalIndices indices;
                forEach<0, dimension>([&]<int j>() {
                    const auto& referenceIndex = std::get<j>(referenceIndices);
                    const auto& intervalIndex  = std::get<j>(i_localIndices);
                    const auto& localSize      = i_grid.template localSize<j>();
                    const auto  valueIndex     = referenceIndex + intervalIndex;

                    // TODO customize extrapolation?
                    std::get<j>(indices) = std::clamp(valueIndex, 0L, localSize - 1);
                });
                const auto valueIndex = i_grid.globalIndex(indices);
                std::get<i>(values)   = i_values[valueIndex];
            });
            std::get<lastInterpolatorIndex>(lastInterpolators) = InterpolatorImpl<dimension - 1>(axis, values.data());
        });

        return lastInterpolators;
    }

    LocalGrid         m_localGrid;
    LastInterpolators m_lastInterpolators;
};

}  // namespace inderp

#endif
