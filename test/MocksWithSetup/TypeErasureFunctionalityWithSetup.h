#pragma once

#include <dependency_injection/TypeErasureFunctionality.h>
#include "CalculatorMockWithClone.h"
#include "MockSetuper.h"

namespace Check
{

    class TypeErasureFunctionalityMockWithSetup final : public virtual TypeErasureFunctionality
    {
    public:
        TypeErasureFunctionalityMockWithSetup()
            : m_mock{std::make_shared<CalculatorMockWithClone>()}
        {
            setupMock<TypeErasureFunctionalityMockWithSetup>(*m_mock);
        }

        int calc() override
        {
            return m_mock->calc();
        }

        int mul(int v) override
        {
            return m_mock->mul(v);
        }

        std::unique_ptr<TypeErasureFunctionality> clone() override
        {
            return m_mock->clone();
        }

    private:
        std::shared_ptr<CalculatorMockWithClone> m_mock;
    };

    std::unique_ptr<TypeErasureFunctionality> TypeErasureFunctionality::create()
    {
        return std::make_unique<TypeErasureFunctionalityMockWithSetup>();
    }

}