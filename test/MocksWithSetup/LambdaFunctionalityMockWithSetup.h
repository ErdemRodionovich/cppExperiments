#pragma once

#include <dependency_injection/LambdaFunctionality.h>
#include "CalculatorMock.h"
#include "MockSetuper.h"

namespace Check
{

    class MockForLambdas
    {
    };

    LambdaFunctionality createLambda()
    {
        auto mock = std::make_shared<CalculatorMock>();
        setupMock<MockForLambdas>(*mock);
        return LambdaFunctionality{
            .calc = [mock]()
            { return mock->calc(); },
            .mul = [mock](int v)
            { return mock->mul(v); }};
    }

}