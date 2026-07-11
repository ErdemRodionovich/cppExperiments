#pragma once

#include <dependency_injection/FunctionPointers.h>
#include <NameOf.h>

namespace Check
{

    class FunctionPointersImpl : public FunctionPointersFunctionality
    {
    public:
        FunctionPointersImpl() : FunctionPointersFunctionality(calculate, multiply) {}

        static int calculate(FunctionPointersFunctionality *ancestor)
        {
            FunctionPointersImpl *me = static_cast<FunctionPointersImpl *>(ancestor);
            return ++me->m_v;
        }

        static int multiply(FunctionPointersFunctionality *ancestor, int v)
        {
            FunctionPointersImpl *me = static_cast<FunctionPointersImpl *>(ancestor);
            me->m_v *= v;
            return me->m_v;
        }

    private:
        int m_v{0};
    };

    std::unique_ptr<FunctionPointersFunctionality> FunctionPointersFunctionality::create()
    {
        return std::make_unique<FunctionPointersImpl>();
    }

}

DefineNameOf(Check::FunctionPointersImpl);