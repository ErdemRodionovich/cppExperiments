#pragma once

#include <dependency_injection/TypeErasureFunctionality.h>
#include "CalculatorMockWithClone.h"

namespace Check
{

    class TypeErasureFunctionalityMock : public virtual TypeErasureFunctionality
    {
    public:
        using CalculatorWithCloneCreator = std::function<std::shared_ptr<CalculatorMockWithClone>()>;
        static inline CalculatorWithCloneCreator s_mockCreator;

        TypeErasureFunctionalityMock()
            : m_mock{s_mockCreator()}
        {
            if (!m_mock)
            {
                throw MockIsNotCreated("Mock was not created in TypeErasureFunctionalityMock!");
            }
        }

        std::unique_ptr<TypeErasureFunctionality> clone()
        {
            return m_mock->clone();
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
        std::shared_ptr<CalculatorMockWithClone> m_mock;
    };

    std::unique_ptr<TypeErasureFunctionality> TypeErasureFunctionality::create()
    {
        return std::make_unique<TypeErasureFunctionalityMock>();
    }
}