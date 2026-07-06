#pragma once

#include <memory>

namespace Check
{

    template <class Derived>
    class CRTP_Base
    {
    public:
        virtual ~CRTP_Base() = default;

        int calc()
        {
            return static_cast<Derived *>(this)->calcImpl();
        }
    };

}
