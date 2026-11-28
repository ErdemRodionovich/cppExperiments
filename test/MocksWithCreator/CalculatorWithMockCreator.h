#pragma once

#include "CalculatorMockCreator.h"

namespace Check
{

    template <typename Derived>
    class CalculatorWithMockCreator
    {
    public:
        static inline CalculatorMockCreator s_mockCreator;

        CalculatorWithMockCreator()
            : m_mock{s_mockCreator()}
        {
            if (!m_mock)
            {
                throw MockIsNotCreated(std::string("Mock was not created in ") + NameOf<Derived>::name + "!");
            }
        }

        int calc()
        {
            return m_mock->calc();
        }

        int mul(int v)
        {
            return m_mock->mul(v);
        }

    private:
        std::shared_ptr<CalculatorMock> m_mock;
    };
}