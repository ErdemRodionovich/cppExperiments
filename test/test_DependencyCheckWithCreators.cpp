#include <gtest/gtest.h>

#include "DependencyCheck.h"
#include "TypeErasureMock.h"
#include "IFunctionalityMock.h"
#include "RelativeFunctionalityMock.h"
#include "CRTP_DerivedMock.h"
#include "TypeErasureFunctionalityMock.h"
#include "FunctionPointersMock.h"

using namespace ::testing;
using namespace Check;

class SimpleCalculatorMock : public CalculatorWithMockCreator<SimpleCalculatorMock>
{
};
DefineNameOf(SimpleCalculatorMock);

Check::LambdaFunctionality Check::createLambda()
{
    auto mock = std::make_shared<CalculatorMock>();

    EXPECT_CALL(*mock, calc).Times(1).WillOnce(Return(1));
    EXPECT_CALL(*mock, mul).Times(1).WillOnce(Return(2));

    return Check::LambdaFunctionality{
        .calc = [mock]()
        { return mock->calc(); },
        .mul = [mock](int v)
        { return mock->mul(v); }};
}

TEST(DependencyCheckTest, happyUseCase)
{
    auto mockCreator = []()
    {
        auto mock = std::make_shared<CalculatorMock>();
        EXPECT_CALL(*mock, calc).Times(1).WillOnce(Return(1));
        EXPECT_CALL(*mock, mul).Times(1).WillOnce(Return(2));
        return mock;
    };

    TypeErasureMock::s_mockCreator = mockCreator;
    SimpleCalculatorMock::s_mockCreator = mockCreator;
    CRTP_DerivedMock::s_mockCreator = mockCreator;
    Check::FunctionPointersMock::s_mockCreator = mockCreator;
    IFuntionalityMock::s_mockCreator = mockCreator;
    Check::RelativeFunctionalityImpl::s_mockCreator = mockCreator;

    auto mockWithCloneCreator = []()
    {
        auto mock = std::make_shared<CalculatorMockWithClone>();
        EXPECT_CALL(*mock, calc).Times(1).WillOnce(Return(1));
        EXPECT_CALL(*mock, mul).Times(1).WillOnce(Return(2));
        return mock;
    };

    TypeErasureFunctionalityMock::s_mockCreator = mockWithCloneCreator;

    auto checker = Check::Checker<TypeErasureMock, CRTP_DerivedMock, SimpleCalculatorMock>(100);
    ASSERT_NO_THROW(checker.measure());
}