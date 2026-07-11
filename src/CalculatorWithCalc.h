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

        int mul(int v)
        {
            m_v *= v;
            return m_v;
        }

    private:
        int m_v{0};
    };

}

DefineNameOf(Check::CalculatorWithCalc);