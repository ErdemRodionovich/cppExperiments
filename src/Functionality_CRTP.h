#pragma once

#include <dependency_injection/CRTP_Functionality.h>
#include <NameOf.h>

namespace Check
{

    class CRTP_Functionality : public CRTP_Base<CRTP_Functionality>
    {
    public:
        int calcImpl()
        {
            return ++m_v;
        }

        int mulImpl(int v)
        {
            m_v *= v;
            return m_v;
        }

    private:
        int m_v{0};
    };

}

DefineNameOf(Check::CRTP_Functionality);
