#pragma once

#include <NameOf.h>

namespace Check
{

    class CalculatorWithCalc
    {
    public:
        int calc()
        {
            return ++m_v;
        }

    private:
        int m_v{0};
    };

}

DefineNameOf(Check::CalculatorWithCalc);