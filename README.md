# C++ experiments

In this repo I do my experiments in order to study C++.
For example, dependency injection experiment in [src/dependency_injection.cpp](src/dependency_injection.cpp).
This is an attempt to answer common question, how to introduce dependency in order to have freedom and flexibilty, with testing done easily.
Here example of output:<br>
```bash
Direct calls: 
1. Check::CalculatorWithCalc - 66835us
2. Check::FunctionPointersImpl - 88075us
3. Check::CRTP_Functionality - 123488us
4. Check::TypeErasureImpl - 148695us
5. std::unique_ptr<Check::IFunctionality> - 228574us
6. std::unique_ptr<Check::FunctionPointersFunctionality> - 260933us
7. Check::RelativeFunctionality - 284201us
8. std::unique_ptr<Check::TypeErasureFunctionality> - 299338us
9. Check::LambdaFunctionality - 362458us

On collection of 1000000 elements:
1. Check::CalculatorWithCalc - 24683us
2. Check::CRTP_Functionality - 28963us
3. Check::TypeErasureImpl - 37456us
4. std::unique_ptr<Check::FunctionPointersFunctionality> - 76989us
5. std::unique_ptr<Check::IFunctionality> - 78330us
6. std::unique_ptr<Check::TypeErasureFunctionality> - 83021us
7. Check::RelativeFunctionality - 104712us
8. Check::LambdaFunctionality - 111363us
```
<br>We can see that in collections of elements for forwarding type, template (i.e. `Check::CalculatorWithCalc`) is fastest, obviously :)
<br>Then we have `Check::CRTP_Functionality` - but here there is no one type of base class :(
<br>Third is `Check::TypeErasureImpl` via template, just wanted to see what if call virtual functions without pointer overhead.
<br>Forth is `std::unique_ptr<Check::FunctionPointersFunctionality>` function pointers, here idea was to replace virtual table by pointers to functions.
<br>Fifth is `std::unique_ptr<Check::IFunctionality>` classic virtual interfaces, here we have full freedom, but it costs.
<br>Sixth is `std::unique_ptr<Check::TypeErasureFunctionality>` similar to classic virtual interfaces, but has one more pointer overhead.
<br>Seventh is `Check::RelativeFunctionality` pimpl idiom, but it has constraint: you have only one actual implementation type.
<br>Eighth is `Check::LambdaFunctionality` suprisingly.


| Type                                                                                                          | Duration of 10 mln direct<br>consequtive calls | Duration of 1 mln calls on<br>instances in collection | Count of points to change<br>type of implementation,<br>where N is number of places of usage | Ability to have more than one<br>type of implementation in<br>the same place | Ability to change implementation<br>in runtime                        |
| ------------------------------------------------------------------------------------------------------------- | ---------------------------------------------- | ----------------------------------------------------- | -------------------------------------------------------------------------------------------- | ---------------------------------------------------------------------------- | --------------------------------------------------------------------- |
| [Check::CalculatorWithCalc](src/CalculatorWithCalc.h)                                                         | 66835us                                        | 24683us                                               | N                                                                                            | no                                                                           | no                                                                    |
| [Check::CRTP_Functionality](include/dependency_injection/CRTP_Functionality.h)                                | 123488us                                       | 28963us                                               | N                                                                                            | no                                                                           | no                                                                    |
| [Check::TypeErasureImpl](src/TypeErasureImpl.h)                                                               | 148695us                                       | 37456us                                               | 1                                                                                            | no                                                                           | no                                                                    |
| [std::unique_ptr\<Check::FunctionPointersFunctionality\>](include/dependency_injection/FunctionPointers.h)    | 260933us                                       | 76989us                                               | 1                                                                                            | yes                                                                          | yes                                                                   |
| [std::unique_ptr\<Check::IFunctionality\>](include/dependency_injection/IFunctionality.h)                     | 228574us                                       | 78330us                                               | 1                                                                                            | yes                                                                          | yes                                                                   |
| [std::unique_ptr\<Check::TypeErasureFunctionality\>](include/dependency_injection/TypeErasureFunctionality.h) | 299338us                                       | 83021us                                               | 1                                                                                            | yes                                                                          | yes                                                                   |
| [Check::RelativeFunctionality](include/dependency_injection/RelativeFunctionality.h)                          | 284201us                                       | 104712us                                              | 1                                                                                            | no                                                                           | no                                                                    |
| [Check::LambdaFunctionality](include/dependency_injection/LambdaFunctionality.h)                              | 362458us                                       | 111363us                                              | 1, if function-fabric creates lambdas,<br>N otherwise                                        | no                                                                           | yes, if function-fabric can create different lambdas,<br>no otherwise |
| [Check::FunctionPointersImpl](src/FunctionPointersImpl.h)                                                     | 88075us                                        |                                                       | N                                                                                            | no                                                                           | yes (pointer to function can be set)                                  |


## Testing
I made two approaches for mocking dependencies in [DependencyCheck.h](src/DependencyCheck.h):
* [With mock creator static member function](test/test_DependencyCheckWithCreators.cpp) in each dependency
* [With mock setup function, which is called in each dependency's constructor](test/test_DependencyCheckWithSetups.cpp)

For each dependency I was forced to make a wrapper around actual mock, since mock cannot be copied and moved, while dependencies in [DependencyCheck.h](src/DependencyCheck.h) should be copiable. 
<br>Mock creator allows you to save shared_ptr to mock and work with it several times during test which is convenient. In opposite, mock setup function forces you to setup mock at creation only once. And since setup function should be free function, it seems not so convenient and adjustable for each test case - if you need different setup for mock you need to redefine setup function which forces you to make another test cpp file. While with mock creator static members you can reassign required lambda creator in test's body. And mock creators approach does not allow you to launch tests in parallel, since they will interfere each other (if each test sets own creators). In mock setup functions approach you can launch tests in parallel if it is possible, i.e. mocks setup remains the same for all tests.
<br>In both approaches I found [LambdaFunctionality](include/dependency_injection/LambdaFunctionality.h) as most easy dependency to mock.
<br>I plan to move measurements on one instance from [dependency_injection.cpp](src/dependency_injection.cpp) into separate class and pass dependencies through constructor and try to mock them - this should be easy. But we will see.

TODO: 
* V - add `mul` to functionality, with the same shared state with `calc`
* V - cover by unit tests `DependencyCheck`, how easily can each mechanism be mocked? - hard :(
* make table of results auto refreshable
* add second types of implementation wherever possible
* move measurements on one instance from [dependency_injection.cpp](src/dependency_injection.cpp) into separate class and cover by tests, how easy? 

<br>What about `std::variant`? I think there is no reason to use `std::variant` as mechanism for dependency injection. You have to provide actual implementation type with `std::variant`, then just use template/concept, it is better and faster.