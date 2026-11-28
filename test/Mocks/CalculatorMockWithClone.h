#pragma once

#include "CalculatorMock.h"

namespace Check
{

    class CalculatorMockWithClone : public CalculatorMock
    {
    public:
        MOCK_METHOD((std::unique_ptr<TypeErasureFunctionality>), clone, ());
    };

}