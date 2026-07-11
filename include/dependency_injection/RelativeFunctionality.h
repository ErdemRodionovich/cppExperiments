#ifndef RELATIVE_FUNCTIONALITY_H
#define RELATIVE_FUNCTIONALITY_H

#include <memory>
#include <NameOf.h>

namespace Check
{

    class RelativeFunctionalityImpl;

    class RelativeFunctionality
    {
    public:
        RelativeFunctionality();
        ~RelativeFunctionality() noexcept;
        RelativeFunctionality(const RelativeFunctionality &other);
        RelativeFunctionality &operator=(const RelativeFunctionality &other);
        RelativeFunctionality(RelativeFunctionality &&other) noexcept;
        RelativeFunctionality &operator=(RelativeFunctionality &&other) noexcept;

        int calc();
        int mul(int v);

    private:
        std::unique_ptr<RelativeFunctionalityImpl> m_impl{nullptr};
    };

}

DefineNameOf(Check::RelativeFunctionality);

#endif