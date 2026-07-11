#pragma once

#include <functional>
#include <NameOf.h>

namespace Check
{

    struct LambdaFunctionality
    {
        std::function<int()> calc;
        std::function<int(int)> mul;
    };

    LambdaFunctionality createLambda();

}

DefineNameOf(Check::LambdaFunctionality);