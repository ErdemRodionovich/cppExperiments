#pragma once

#include <dependency_injection/CRTP_Functionality.h>
#include "CalculatorImplMockWithSetup.h"

namespace Check
{

    class CRTP_DerivedMockWithSetup : public Check::CRTP_Base<CRTP_DerivedMockWithSetup>, public CalculatorImplMockWithSetup<CRTP_DerivedMockWithSetup>
    {
    };

}

DefineNameOf(Check::CRTP_DerivedMockWithSetup);