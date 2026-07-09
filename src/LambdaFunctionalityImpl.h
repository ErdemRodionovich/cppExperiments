#include <functional>
#include <NameOf.h>

namespace Check
{

    std::function<int()> createLambda()
    {
        int v = 0;
        return {[v]() mutable
                {
                    return ++v;
                }};
    };
}

DefineNameOf(std::function<int()>);