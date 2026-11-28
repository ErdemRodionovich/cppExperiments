#pragma once

#include <dependency_injection/IFunctionality.h>
#include "CalculatorMockCreator.h"

namespace Check
{

    class IFuntionalityMock final : public virtual IFunctionality
    {
    public:
        static inline CalculatorMockCreator s_mockCreator;

        IFuntionalityMock()
            : m_mock{s_mockCreator()}
        {
            if (!m_mock)
            {
                throw MockIsNotCreated("Mock was not created in IFunctionalityMock!");
            }
        }

        int calc() override
        {
            return m_mock->calc();
        }

        int mul(int v) override
        {
            return m_mock->mul(v);
        }

    private:
        std::shared_ptr<CalculatorMock> m_mock;
    };

    std::unique_ptr<IFunctionality> IFunctionality::create()
    {
        return std::make_unique<IFuntionalityMock>();
    }
}