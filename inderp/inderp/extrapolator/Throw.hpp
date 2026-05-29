#ifndef _THROW_HPP_INCLUDED_
#define _THROW_HPP_INCLUDED_

namespace inderp
{
class Throw
{
public:
    template<typename Value, typename Axis, typename Index, typename ValuesGetter>
    Value extrapolateLeft(const Axis& i_axis, const Index& i_offset, const ValuesGetter& i_valueGetter)
    {
        throw std::runtime_error(exceptionMessage(i_axis, i_offset));
    }

    template<typename Value, typename Axis, typename Index, typename ValuesGetter>
    Value extrapolateRight(const Axis& i_axis, const Index& i_offset, const ValuesGetter& i_valueGetter)
    {
        throw std::runtime_error(exceptionMessage(i_axis, i_axis.size() + i_offset));
    }

private:
    template<typename Axis, typename Index>
    std::string exceptionMessage(const Axis& i_axis, const Index& i_index)
    {
        return "No value at index " + std::to_string(i_index) + " of axis [" + std::to_string(i_axis.start()) + ", " +
               std::to_string(i_axis.stop()) + "]";
    }
};
}  // namespace inderp

#endif
