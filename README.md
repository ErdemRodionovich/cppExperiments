# C++ experiments

In this repo I do my experiments in order to study C++.
For example, dependency injection experiment in [src/dependency_injection.cpp](src/dependency_injection.cpp).
This is an attempt to answer common question, how to introduce dependency in order to have freedom and flexibilty, with testing done easily.
Here example of output:<br>
```bash
Check::RelativeFunctionality: 276528us
std::unique_ptr<Check::IFunctionality>: 238697us
Check::CRTP_Functionality: 124628us
Check::CalculatorWithCalc: 62832us
Check::TypeErasureImpl: 163598us
std::unique_ptr<Check::TypeErasureFunctionality>: 305620us
Check::FunctionPointersImpl: 97183us
std::unique_ptr<Check::FunctionPointersFunctionality>: 270036us
std::function<int()>: 296619us
Collection of 1000000 of Check::RelativeFunctionality took 41633us
Collection of 1000000 of std::unique_ptr<Check::IFunctionality> took 81892us
Collection of 1000000 of Check::CRTP_Functionality took 23365us
Collection of 1000000 of Check::CalculatorWithCalc took 20741us
Collection of 1000000 of Check::TypeErasureImpl took 35358us
Collection of 1000000 of std::unique_ptr<Check::TypeErasureFunctionality> took 159806us
Collection of 1000000 of std::unique_ptr<Check::FunctionPointersFunctionality> took 97524us
Collection of 1000000 of std::function<int()> took 58513us
```
<br>We can see that in collections of elements for forwarding type, template is fastest, obviously :)
<br>Then we have `Check::CRTP_Functionality` - but here there is no one type of base class :(
<br>Third is `Check::TypeErasureImpl` via template, just wanted to see what if call virtual functions without pointer overhead.
<br>Forth is `Check::RelativeFunctionality` pimpl idiom, but it has constraint: you have only one actual implementation type.
<br>Fifth is `std::unique_ptr<Check::IFunctionality>` classic virtual interfaces, here we have full freedom, but it costs.
<br>Sixth is `std::unique_ptr<Check::FunctionPointersFunctionality>` function pointers, here idea was to replace virtual table by pointers to functions, but my implementation is not good, need to be updated.
<br>And make more informative comparison table.


| Type                                                                                                          | Duration of 10 mln direct<br>consequtive calls | Duration of 1 mln calls on<br>instances in collection | Count of points to change<br>type of implementation,<br>where N is number of places of usage | Ability to have more than one<br>type of implementation in<br>the same place | Ability to change implementation<br>in runtime                        |
| ------------------------------------------------------------------------------------------------------------- | ---------------------------------------------- | ----------------------------------------------------- | -------------------------------------------------------------------------------------------- | ---------------------------------------------------------------------------- | --------------------------------------------------------------------- |
| [Check::RelativeFunctionality](include/dependency_injection/RelativeFunctionality.h)                          | 276528us                                       | 41633us                                               | 1                                                                                            | no                                                                           | no                                                                    |
| [std::unique_ptr\<Check::IFunctionality\>](include/dependency_injection/IFunctionality.h)                     | 238697us                                       | 81892us                                               | 1                                                                                            | yes                                                                          | yes                                                                   |
| [Check::CRTP_Functionality](include/dependency_injection/CRTP_Functionality.h)                                | 124628us                                       | 23365us                                               | N                                                                                            | no                                                                           | no                                                                    |
| [Check::CalculatorWithCalc](src/CalculatorWithCalc.h)                                                         | 62832us                                        | 20741us                                               | N                                                                                            | no                                                                           | no                                                                    |
| [Check::TypeErasureImpl](src/TypeErasureImpl.h)                                                               | 163598us                                       | 35358us                                               | 1                                                                                            | no                                                                           | no                                                                    |
| [std::unique_ptr\<Check::TypeErasureFunctionality\>](include/dependency_injection/TypeErasureFunctionality.h) | 305620us                                       | 159806us                                              | 1                                                                                            | yes                                                                          | yes                                                                   |
| [Check::FunctionPointersImpl](src/FunctionPointersImpl.h)                                                     | 97183us                                        |                                                       | N                                                                                            | no                                                                           | yes (pointer to function can be set)                                  |
| [std::unique_ptr\<Check::FunctionPointersFunctionality\>](include/dependency_injection/FunctionPointers.h)    | 270036us                                       | 97524us                                               | 1                                                                                            | yes                                                                          | yes                                                                   |
| std::function\<int()\>                                                                                        | 296619us                                       | 58513us                                               | 1, if function-fabric creates lambdas,<br>N otherwise                                        | no                                                                           | yes, if function-fabric can create different lambdas,<br>no otherwise |


TODO: 
* add `mul` to functionality, with the same shared state with `calc`
* cover by unit tests `DependencyCheck`, how easily can each mechanism be mocked?

<br>What about `std::variant`? I think there is no reason to use `std::variant` as mechanism for dependency injection. You have to provide actual implementation type with `std::variant`, then just use template/concept, it is better and faster.