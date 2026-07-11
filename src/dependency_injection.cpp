#include <iostream>
#include <chrono>
#include <type_traits>
#include "DependencyCheck.h"
#include "Functionality_CRTP.h"
#include "CalculatorWithCalc.h"
#include "TypeErasureImpl.h"
#include "FunctionPointersImpl.h"
#include "LambdaFunctionalityImpl.h"

using namespace Check;

template <typename T>
Measurement measure(T calculator)
{
    // average
    auto start = std::chrono::high_resolution_clock::now();
    for (int j = 0; j < 2; ++j)
    {
        for (int i = 0; i < 100; ++i)
        {
            calc(calculator);
        }
        for (int i = 0; i < 10; ++i)
        {
            mul(calculator, 2);
        }
    }
    for (int i = 0; i < 10000000; ++i)
    {
        calc(calculator);
    }
    auto end = std::chrono::high_resolution_clock::now();
    return Measurement{.nameOfType = NameOf<T>::name, .duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start)};
}

void print(const std::set<Measurement> &measurements)
{
    int i = 1;
    for (const auto &m : measurements)
    {
        std::cout << i << ". " << m.nameOfType << " - " << m.duration << "\n";
        ++i;
    }
}

int main(int, char **)
{
    std::set<Measurement> results;

    results.insert(measure(RelativeFunctionality{}));
    results.insert(measure(IFunctionality::create()));
    results.insert(measure(CRTP_Functionality{}));
    results.insert(measure(CalculatorWithCalc{}));
    results.insert(measure(TypeErasureImpl{}));
    results.insert(measure(TypeErasureFunctionality::create()));
    results.insert(measure(FunctionPointersImpl{}));
    results.insert(measure(FunctionPointersFunctionality::create()));
    results.insert(measure(createLambda()));

    std::cout << "Direct calls: \n";
    print(results);

    Checker<TypeErasureImpl, CRTP_Functionality, CalculatorWithCalc> c{};
    std::cout << "\nOn collection of " << c.count() << " elements:\n";
    print(c.measure());

    return 0;
}