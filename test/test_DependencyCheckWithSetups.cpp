#include <gtest/gtest.h>

#include "DependencyCheck.h"
#include "CalculatorMockWithSetup.h"
#include "CRTP_DerivedMock_WithSetup.h"
#include "FunctionPointersMockWithSetup.h"
#include "IFunctionalityMockWithSetup.h"
#include "LambdaFunctionalityMockWithSetup.h"
#include "RelativeFunctionalityMockWithSetup.h"
#include "TypeErasureFunctionalityWithSetup.h"
#include "TypeErasureMockWithSetup.h"

using namespace ::testing;

namespace Check
{

    template <typename SeparatorType, typename MockType>
    void setupMock(MockType &mock)
    {
        EXPECT_CALL(mock, calc).Times(1).WillOnce(Return(1));
        EXPECT_CALL(mock, mul).Times(1).WillOnce(Return(2));
    }

    class SimpleCalculatorMockWithSetup : public CalculatorMockWithSetup<SimpleCalculatorMockWithSetup>
    {
    };

}

DefineNameOf(Check::SimpleCalculatorMockWithSetup);

using namespace Check;

TEST(DependencyCheckTestWithSetups, happyUseCase)
{
    auto checker = Checker<TypeErasureMockWithSetup, CRTP_DerivedMockWithSetup, SimpleCalculatorMockWithSetup>(100);
    ASSERT_NO_THROW(checker.measure());
}