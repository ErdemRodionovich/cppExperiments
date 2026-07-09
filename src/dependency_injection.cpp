#include <iostream>
#include <chrono>
#include <type_traits>
#include "DependencyCheck.h"
#include "Functionality_CRTP.h"
#include "CalculatorWithCalc.h"
#include "TypeErasureImpl.h"
#include "FunctionPointersImpl.h"
#include "LambdaFunctionalityImpl.h"

template <typename T>
void measure(T calculator)
{
    // average
    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < 10000000; ++i)
    {
        Check::calc(calculator);
    }
    auto end = std::chrono::high_resolution_clock::now();
    std::cout << NameOf<T>::name << ": " << std::chrono::duration_cast<std::chrono::microseconds>(end - start) << std::endl;
}

int main(int, char **)
{
    measure(Check::RelativeFunctionality{});
    measure(Check::IFunctionality::create());
    measure(Check::CRTP_Functionality{});
    measure(Check::CalculatorWithCalc{});
    measure(Check::TypeErasureImpl{});
    measure(Check::TypeErasureFunctionality::create());
    measure(Check::FunctionPointersImpl{});
    measure(Check::FunctionPointersFunctionality::create());
    int v = 0;
    measure(std::function<int()>{[v]() mutable
                                 {
                                     return ++v;
                                 }});

    Check::Checker<Check::TypeErasureImpl, Check::CRTP_Functionality, Check::CalculatorWithCalc> c{[]()
                                                                                                   { return Check::createLambda(); }};
    c.measure();

    return 0;
}