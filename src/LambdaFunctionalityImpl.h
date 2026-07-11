#include <dependency_injection/LambdaFunctionality.h>
#include <NameOf.h>
#include <memory>

namespace Check
{

    LambdaFunctionality createLambda()
    {
        std::shared_ptr<int> v = std::make_shared<int>();

        LambdaFunctionality result{.calc = {[v]()
                                            {
                                                return ++(*v);
                                            }},
                                   .mul = {[v](int m)
                                           {
                                               (*v) *= m;
                                               return *v;
                                           }}};

        return result;
    };
}

DefineNameOf(std::function<int()>);