#pragma once

#include <dependency_injection/FunctionPointers.h>
#include "CalculatorImplMockWithSetup.h"

namespace Check
{

    class FunctionPointersMockWithSetup : public FunctionPointersFunctionality, public CalculatorImplMockWithSetup<FunctionPointersMockWithSetup>
    {
    public:
        FunctionPointersMockWithSetup() : FunctionPointersFunctionality(calculate, multiply), CalculatorImplMockWithSetup<FunctionPointersMockWithSetup>()
        {
        }

        static int calculate(FunctionPointersFunctionality *ancestor)
        {
            FunctionPointersMockWithSetup *me = static_cast<FunctionPointersMockWithSetup *>(ancestor);
            return me->calcImpl();
        }

        static int multiply(FunctionPointersFunctionality *ancestor, int v)
        {
            FunctionPointersMockWithSetup *me = static_cast<FunctionPointersMockWithSetup *>(ancestor);
            return me->mulImpl(v);
        }
    };

    std::unique_ptr<FunctionPointersFunctionality> FunctionPointersFunctionality::create()
    {
        return std::make_unique<FunctionPointersMockWithSetup>();
    }

}