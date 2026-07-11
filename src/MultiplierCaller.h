#pragma once

namespace Check
{

    template <typename T>
    concept HasMul = requires(T x, int v) { v = x.mul(v); };

    template <typename T>
    concept HasArrowMul = requires(T x, int v) { v = x->mul(v); };

    template <HasMul T>
    inline int mul(T &multiplier, int v)
    {
        return multiplier.mul(v);
    }

    template <HasArrowMul T>
    inline int mul(T &multiplier, int v)
    {
        return multiplier->mul(v);
    }

}