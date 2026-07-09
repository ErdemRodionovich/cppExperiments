#pragma once

namespace Check
{

    template <typename T>
    concept HasCalc = requires(T x) { x.calc(); };

    template <typename T>
    concept HasArrowCalc = requires(T x) { x->calc(); };

    template <typename T>
    concept HasCallOperator = requires(T x) { x(); };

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

    template <HasCallOperator T>
    inline int calc(T &calculator)
    {
        return calculator();
    }

}