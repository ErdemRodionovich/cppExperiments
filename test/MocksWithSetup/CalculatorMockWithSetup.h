#pragma once

#include <NameOf.h>
#include <gmock/gmock.h>
#include "CalculatorMock.h"
#include "MockSetuper.h"

namespace Check
{

    template <typename DerivedMock>
    class CalculatorMockWithSetup
    {
    public:
        CalculatorMockWithSetup()
            : m_mock{std::make_shared<CalculatorMock>()}
        {
            setupMock<DerivedMock>(*m_mock);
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