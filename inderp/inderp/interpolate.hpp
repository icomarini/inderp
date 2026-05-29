#ifndef _INTERPOLATE_HPP_INCLUDED_
#define _INTERPOLATE_HPP_INCLUDED_

#include "inderp/interpolator/Interpolator.hpp"

#include <optional>

namespace inderp
{
// single point
template<typename Grid, typename Value, typename... Policies>
Value interpolate(const Grid&                       i_grid,         //
                  const Value* const                i_values,       //
                  const typename Grid::Coordinates& i_coordinates,  //
                  const std::tuple<Policies...>&    i_policies)
{
    const auto [localIndices, coordinates] = i_grid.find(i_coordinates);
    const Interpolator interpolator(i_grid, i_values, localIndices, i_policies);
    return interpolator.evaluate(coordinates);
}

// points from grid
template<typename Grid, typename Value, typename InterpolatedGrid, typename... Policies>
void interpolate(const Grid&                    i_grid,              //
                 const Value* const             i_values,            //
                 const InterpolatedGrid&        i_interpolatedGrid,  //
                 const std::tuple<Policies...>& i_policies,          //
                 Value* const                   o_interpolatedValues)
{
    static_assert(Grid::dimension == InterpolatedGrid::dimension);
    static_assert(std::is_same_v<typename Grid::Coordinates, typename InterpolatedGrid::Coordinates>);

    std::optional<Interpolator<Grid, Value, Policies...>> interpolator;
    typename Grid::LocalIndices                           previousLocalIndices;

    for (std::size_t idx = 0; idx < i_interpolatedGrid.globalSize(); ++idx)
    {
        const auto [localIndices, coordinates] = i_grid.find(i_interpolatedGrid.at(idx));

        if (!interpolator.has_value() || !equal(previousLocalIndices, localIndices))
        {
            interpolator.emplace(i_grid, i_values, localIndices, i_policies);
            previousLocalIndices = localIndices;
        }

        o_interpolatedValues[idx] = interpolator->evaluate(coordinates);
    }
}

// points from vector
template<typename Grid, typename Value, typename... Policies>
void interpolate(const Grid&                             i_grid,         //
                 const Value* const                      i_values,       //
                 const typename Grid::Coordinates* const i_coordinates,  //
                 const std::size_t                       i_size,         //
                 const std::tuple<Policies...>&          i_policies,     //
                 Value* const                            o_interpolatedValues)
{
    std::optional<Interpolator<Grid, Value, Policies...>> interpolator;
    typename Grid::LocalIndices                           previousLocalIndices;

    for (std::size_t idx = 0; idx < i_size; ++idx)
    {
        const auto [localIndices, coordinates] = i_grid.find(i_coordinates[idx]);

        if (!interpolator.has_value() || !equal(previousLocalIndices, localIndices))
        {
            interpolator.emplace(i_grid, i_values, localIndices, i_policies);
            previousLocalIndices = localIndices;
        }

        o_interpolatedValues[idx] = interpolator->evaluate(coordinates);
    }
}

}  // namespace inderp

#endif
