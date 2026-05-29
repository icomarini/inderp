#ifndef _LINEAR_EXTRAPOLATION_HPP_INCLUDED_
#define _LINEAR_EXTRAPOLATION_HPP_INCLUDED_

#include <stdexcept>

namespace inderp
{
class LinearExtrapolation
{
public:
    template<typename Value, typename Axis, typename Index, typename ValuesGetter>
    Value extrapolateLeft(const Axis& i_axis, const Index& i_offset, const ValuesGetter& i_valueGetter)
    {
        if (i_axis.size() < 2)
        {
            throw;
        }

        const auto& x0 = i_axis.at(0);
        const auto& x1 = i_axis.at(1);

        const auto& y0 = i_valueGetter(0);
        const auto& y1 = i_valueGetter(1);

        const auto x = i_axis.step(0) * i_offset + i_axis.start();
        const auto y = y0 + (x - x0) * (y1 - y0) / (x1 - x0);

        return y;
    }

    template<typename Value, typename Axis, typename Index, typename ValuesGetter>
    Value extrapolateRight(const Axis& i_axis, const Index& i_offset, const ValuesGetter& i_valueGetter)
    {
        if (i_axis.size() < 2)
        {
            throw;
        }

        const auto& size = i_axis.size();

        const auto& x0 = i_axis.at(size - 2);
        const auto& x1 = i_axis.at(size - 1);

        const auto& y0 = i_valueGetter(size - 2);
        const auto& y1 = i_valueGetter(size - 1);

        const auto x = i_axis.step(size - 1) * i_offset + i_axis.stop();
        const auto y = y0 + (x - x0) * (y1 - y0) / (x1 - x0);

        return y;
    }
};

}  // namespace inderp

#endif
