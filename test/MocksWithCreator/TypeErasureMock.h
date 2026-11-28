#pragma once

#include "CalculatorWithMockCreator.h"
#include <NameOf.h>

namespace Check
{

    class TypeErasureMock : public CalculatorWithMockCreator<TypeErasureMock>
    {
    };

}

DefineNameOf(Check::TypeErasureMock);