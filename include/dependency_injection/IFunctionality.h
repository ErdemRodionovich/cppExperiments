#ifndef IFUNCTIONALITY_H
#define IFUNCTIONALITY_H

#include <memory>
#include <NameOf.h>

namespace Check
{
    class IFunctionality
    {
    public:
        static std::unique_ptr<IFunctionality> create();
        virtual ~IFunctionality() = default;
        virtual int calc() = 0;
        virtual int mul(int v) = 0;
    };

}

DefineNameOf(std::unique_ptr<Check::IFunctionality>);

#endif