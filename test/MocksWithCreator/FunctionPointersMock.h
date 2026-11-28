#pragma once

#include <dependency_injection/FunctionPointers.h>
#include "CalculatorMockCreator.h"

namespace Check
{

    class FunctionPointersMock : public FunctionPointersFunctionality
    {
    public:
        static inline CalculatorMockCreator s_mockCreator;

        FunctionPointersMock() : FunctionPointersFunctionality(calculate, multiply),
                                 m_mock{s_mockCreator()}
        {
            if (!m_mock)
            {
                throw MockIsNotCreated("Mock was not created in FunctionPointersMock!");
            }
        }

        static int calculate(FunctionPointersFunctionality *ancestor)
        {
            FunctionPointersMock *me = static_cast<FunctionPointersMock *>(ancestor);
            return me->m_mock->calc();
        }

        static int multiply(FunctionPointersFunctionality *ancestor, int v)
        {
            FunctionPointersMock *me = static_cast<FunctionPointersMock *>(ancestor);
            return me->m_mock->mul(v);
        }

    private:
        std::shared_ptr<CalculatorMock> m_mock;
    };

    std::unique_ptr<FunctionPointersFunctionality> FunctionPointersFunctionality::create()
    {
        return std::make_unique<FunctionPointersMock>();
    }

}