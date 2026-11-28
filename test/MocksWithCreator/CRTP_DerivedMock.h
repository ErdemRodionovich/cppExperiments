#pragma once

#include <dependency_injection/CRTP_Functionality.h>
#include "CalculatorWithMockCreator.h"

namespace Check
{

    class CRTP_DerivedMock : public CRTP_Base<CRTP_DerivedMock>
    {
    public:
        static inline CalculatorMockCreator s_mockCreator;
        CRTP_DerivedMock()
            : CRTP_Base<CRTP_DerivedMock>(), m_mock{s_mockCreator()}
        {
            if (!m_mock)
            {
                throw MockIsNotCreated("Mock was not created in CRTP_DerivedMock!");
            }
        }

        int calcImpl()
        {
            return m_mock->calc();
        }

        int mulImpl(int v)
        {
            return m_mock->mul(v);
        }

    private:
        std::shared_ptr<CalculatorMock> m_mock;
    };
}

DefineNameOf(Check::CRTP_DerivedMock);