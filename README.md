# C++ experiments

In this repo I do my experiments in order to study C++.
For example, dependency injection experiment in [src/dependency_injection.cpp](src/dependency_injection.cpp).
This is an attempt to answer common question, how to introduce dependency in order to have freedom and flexibilty, with testing done easily.
Here example of output:<br>
```bash
Check::RelativeFunctionality: 280656us
std::unique_ptr<Check::IFunctionality>: 242017us
Check::CRTP_Functionality: 132045us
Check::CalculatorWithCalc: 83208us
Check::TypeErasureImpl: 149768us
std::unique_ptr<Check::TypeErasureFunctionality>: 341267us
Check::FunctionPointersImpl: 91060us
std::unique_ptr<Check::FunctionPointersFunctionality>: 265287us
Collection of 1000000 of Check::RelativeFunctionality took 42042us
Collection of 1000000 of std::unique_ptr<Check::IFunctionality> took 73889us
Collection of 1000000 of Check::CRTP_Functionality took 24239us
Collection of 1000000 of Check::CalculatorWithCalc took 20871us
Collection of 1000000 of Check::TypeErasureImpl took 30167us
Collection of 1000000 of std::unique_ptr<Check::TypeErasureFunctionality> took 122953us
Collection of 1000000 of std::unique_ptr<Check::FunctionPointersFunctionality> took 85684us
```
<br>We can see that in collections of elements for forwarding type, template is fastest, obviously :)
<br>Then we have `Check::CRTP_Functionality` - but here there is no one type of base class :(
<br>Third is `Check::TypeErasureImpl` via template, just wanted to see what if call virtual functions without pointer overhead.
<br>Forth is `Check::RelativeFunctionality` pimpl idiom, but it has constraint: you have only one actual implementation type.
<br>Fifth is `std::unique_ptr<Check::IFunctionality>` classic virtual interfaces, here we have full freedom, but it costs.
<br>Sixth is `std::unique_ptr<Check::FunctionPointersFunctionality>` function pointers, here idea was to replace virtual table by pointers to functions, but my implementation is not good, need to be updated.
<br>Plan to add lambdas via `std::function`. And make more informative comparison table.
<br>What about `std::variant`? I think there is no reason to use `std::variant` as mechanism for dependency injection. You have to provide actual implementation type with `std::variant`, then just use template/concept, it is better and faster.