#pragma once

template <typename T>
struct NameOf
{
    static constexpr auto name = "Not defined!";
};

#define DefineNameOf(T)                  \
    template <>                          \
    struct NameOf<T>                     \
    {                                    \
        static constexpr auto name = #T; \
    };
