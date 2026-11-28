#pragma once

#include <memory>
#include <functional>
#include <stdexcept>
#include "CalculatorMock.h"

namespace Check
{

    using CalculatorMockCreator = std::function<std::shared_ptr<CalculatorMock>()>;

    struct MockIsNotCreated : public std::runtime_error
    {
        using std::runtime_error::runtime_error;
    };

}