#pragma once

#include <memory>
#include <NameOf.h>

namespace Check
{

    class FunctionPointersFunctionality
    {
    public:
        using CalcFunctionPointer = int(FunctionPointersFunctionality *);
        using MulFunctionPointer = int(FunctionPointersFunctionality *, int);

        static std::unique_ptr<FunctionPointersFunctionality> create();

        virtual ~FunctionPointersFunctionality() = default;

        FunctionPointersFunctionality(CalcFunctionPointer calculator, MulFunctionPointer multiplier) : m_calc{calculator}, m_mul{multiplier} {}

        int calc()
        {
            return m_calc(this);
        }

        int mul(int v)
        {
            return m_mul(this, v);
        }

    private:
        CalcFunctionPointer *m_calc;
        MulFunctionPointer *m_mul;
    };

}

DefineNameOf(std::unique_ptr<Check::FunctionPointersFunctionality>);