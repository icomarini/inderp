#ifndef _TENSOR_UTILS_HPP_INCLUDED_
#define _TENSOR_UTILS_HPP_INCLUDED_

#include <tuple>

namespace inderp
{
template<int begin, int end, typename Operation>
constexpr void forEach(const Operation& operation)
{
    static_assert(begin <= end);
    operation.template operator()<begin>();
    if constexpr (begin < end - 1)
    {
        forEach<begin + 1, end>(operation);
    }
}

template<typename... Ts>
constexpr bool equal(const std::tuple<Ts...>& t0, const std::tuple<Ts...>& t1)
{
    bool eq = true;
    forEach<0, sizeof...(Ts)>([&]<int i>() { eq = eq && std::get<i>(t0) == std::get<i>(t1); });
    return eq;
}

template<typename Value0, typename Value1>
constexpr bool equal(const Value0& value0, const Value1& value1, const double tolerance = 1e-10)
{
    // handmade std::abs for constexpr
    if (value0 == value1)
    {
        return true;
    }
    else if (value0 < value1)
    {
        return (value1 - value0) < tolerance;
    }
    else
    {
        return (value0 - value1) < tolerance;
    }
}
}  // namespace inderp

#endif
