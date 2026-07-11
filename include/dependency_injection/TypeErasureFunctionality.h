#pragma once

#include <memory>
#include <NameOf.h>

namespace Check
{

    class TypeErasureFunctionality
    {
    public:
        static std::unique_ptr<TypeErasureFunctionality> create();

        virtual ~TypeErasureFunctionality() = default;

        virtual std::unique_ptr<TypeErasureFunctionality> clone() = 0;

        virtual int calc() = 0;

        virtual int mul(int v) = 0;
    };

}

DefineNameOf(std::unique_ptr<Check::TypeErasureFunctionality>);