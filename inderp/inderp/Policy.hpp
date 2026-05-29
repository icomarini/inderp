#ifndef _POLICY_HPP_INCLUDED_
#define _POLICY_HPP_INCLUDED_

namespace inderp
{
template<typename _Implementation, typename _Extrapolation = void*>
class Policy
{
public:
    using Implementation = _Implementation;
    using Extrapolation  = _Extrapolation;

    template<typename... Args>
    constexpr Policy(const Args&... i_args)
        : m_extrapolation { i_args... }
    {
    }

    const Extrapolation& extrapolation() const
    {
        return m_extrapolation;
    }

private:
    Extrapolation m_extrapolation;
};
}  // namespace inderp

#endif
