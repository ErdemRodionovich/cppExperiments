#pragma once

#include <NameOf.h>
#include <gmock/gmock.h>
#include "CalculatorMock.h"
#include "MockSetuper.h"

namespace Check
{

    template <typename DerivedMock>
    class CalculatorImplMockWithSetup
    {
    public:
        CalculatorImplMockWithSetup()
            : m_mock{std::make_shared<CalculatorMock>()}
        {
            setupMock<DerivedMock>(*m_mock);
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