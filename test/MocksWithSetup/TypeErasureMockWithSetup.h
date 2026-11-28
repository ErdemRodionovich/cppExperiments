#pragma once

#include <NameOf.h>
#include <gmock/gmock.h>
#include "CalculatorMockWithSetup.h"

namespace Check
{

    class TypeErasureMockWithSetup : public CalculatorMockWithSetup<TypeErasureMockWithSetup>
    {
    };

}

DefineNameOf(Check::TypeErasureMockWithSetup);