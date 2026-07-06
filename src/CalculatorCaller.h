#pragma once

namespace Check
{

    template <typename T>
    concept HasCalc = requires(T x) { x.calc(); };

    template <HasCalc T>
    inline int calc(T &calculator)
    {
        return calculator.calc();
    }

    template <typename T>
    inline int calc(T &calculator)
    {
        return calculator->calc();
    }

}