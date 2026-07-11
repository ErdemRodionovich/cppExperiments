#pragma once

namespace Check
{

    template <typename T>
    concept HasCalc = requires(T x, int r) { r = x.calc(); };

    template <typename T>
    concept HasArrowCalc = requires(T x, int r) { r = x->calc(); };

    template <HasCalc T>
    inline int calc(T &calculator)
    {
        return calculator.calc();
    }

    template <HasArrowCalc T>
    inline int calc(T &calculator)
    {
        return calculator->calc();
    }

}