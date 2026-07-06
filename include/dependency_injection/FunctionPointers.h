#pragma once

#include <memory>
#include <NameOf.h>

namespace Check
{

    class FunctionPointersFunctionality
    {
    public:
        using CalcFunctionPointer = int(FunctionPointersFunctionality *);

        static std::unique_ptr<FunctionPointersFunctionality> create();

        virtual ~FunctionPointersFunctionality() = default;

        FunctionPointersFunctionality(CalcFunctionPointer calculator) : m_calc{calculator} {}

        int calc()
        {
            return m_calc(this);
        }

    private:
        CalcFunctionPointer *m_calc;
    };

}

DefineNameOf(std::unique_ptr<Check::FunctionPointersFunctionality>);