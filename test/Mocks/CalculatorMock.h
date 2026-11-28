#pragma once

#include <gmock/gmock.h>

namespace Check
{

    class CalculatorMock
    {
    public:
        MOCK_METHOD(int, calc, ());
        MOCK_METHOD(int, mul, (int));
    };

}