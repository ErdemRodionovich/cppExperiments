#pragma once

#include <dependency_injection/IFunctionality.h>
#include "CalculatorImplMockWithSetup.h"

namespace Check
{

    class IFunctionalityMockWithSetup final : public virtual IFunctionality, public CalculatorImplMockWithSetup<IFunctionalityMockWithSetup>
    {
    public:
        IFunctionalityMockWithSetup() : CalculatorImplMockWithSetup<IFunctionalityMockWithSetup>()
        {
        }

        int calc() override
        {
            return calcImpl();
        }

        int mul(int v) override
        {
            return mulImpl(v);
        }
    };

    std::unique_ptr<IFunctionality> IFunctionality::create()
    {
        return std::make_unique<IFunctionalityMockWithSetup>();
    }
}