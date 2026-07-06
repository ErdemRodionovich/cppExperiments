#pragma once

#include <dependency_injection/FunctionPointers.h>
#include <NameOf.h>

namespace Check
{

    class FunctionPointersImpl : public FunctionPointersFunctionality
    {
    public:
        FunctionPointersImpl() : FunctionPointersFunctionality(calculate) {}

        static int calculate(FunctionPointersFunctionality *ancestor)
        {
            FunctionPointersImpl *me = static_cast<FunctionPointersImpl *>(ancestor);
            return ++me->m_v;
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