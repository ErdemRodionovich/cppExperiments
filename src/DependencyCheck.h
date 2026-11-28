#pragma once

#include <dependency_injection/IFunctionality.h>
#include <dependency_injection/RelativeFunctionality.h>
#include <dependency_injection/CRTP_Functionality.h>
#include <dependency_injection/TypeErasureFunctionality.h>
#include <dependency_injection/FunctionPointers.h>
#include <dependency_injection/LambdaFunctionality.h>
#include "CalculatorCaller.h"
#include "MultiplierCaller.h"
#include <vector>
#include <chrono>
#include <functional>
#include <set>

namespace Check
{
    struct Measurement
    {
        std::string_view nameOfType;
        std::chrono::microseconds duration;

        bool operator<(const Measurement &other) const
        {
            if (duration == other.duration)
            {
                return nameOfType < other.nameOfType;
            }
            return duration < other.duration;
        }
    };

    template <typename T>
    concept HasCalcAndMul = HasCalc<T> && HasMul<T>;

    template <typename TypeErasure, typename CRTP_Derived, HasCalcAndMul CalculatorViaConcept, typename std::enable_if_t<std::is_base_of_v<CRTP_Base<CRTP_Derived>, CRTP_Derived>, bool> = true>
    class Checker
    {
    public:
        Checker(int count = 1000000) : m_count{count}
        {
            for (int i = 0; i < m_count; ++i)
            {
                m_ifunc.push_back(IFunctionality::create());
                m_relative.push_back(RelativeFunctionality{});
                m_crtp.push_back(CRTP_Derived{});
                m_conc.push_back(CalculatorViaConcept{});
                m_typeErasure.push_back(TypeErasure{});
                m_typeErasureByPtr.push_back(TypeErasureFunctionality::create());
                m_functionPointers.push_back(FunctionPointersFunctionality::create());
                m_lambdas.push_back(createLambda());
            }
        }

        std::set<Measurement> measure()
        {
            std::set<Measurement> result;
            result.insert(measureOnCollection(m_relative));
            result.insert(measureOnCollection(m_ifunc));
            result.insert(measureOnCollection(m_crtp));
            result.insert(measureOnCollection(m_conc));
            result.insert(measureOnCollection(m_typeErasure));
            result.insert(measureOnCollection(m_typeErasureByPtr));
            result.insert(measureOnCollection(m_functionPointers));
            result.insert(measureOnCollection(m_lambdas));
            return result;
        }

        int count() const
        {
            return m_count;
        }

    private:
        std::vector<std::unique_ptr<IFunctionality>> m_ifunc;
        std::vector<CRTP_Derived> m_crtp;
        std::vector<RelativeFunctionality> m_relative;
        std::vector<CalculatorViaConcept> m_conc;
        std::vector<TypeErasure> m_typeErasure;
        std::vector<std::unique_ptr<TypeErasureFunctionality>> m_typeErasureByPtr;
        std::vector<std::unique_ptr<FunctionPointersFunctionality>> m_functionPointers;
        std::vector<LambdaFunctionality> m_lambdas;
        int m_count{1000000};

        template <typename T>
        Measurement measureOnCollection(T &collection)
        {
            auto start = std::chrono::high_resolution_clock::now();
            for (auto &it : collection)
            {
                calc(it);
                mul(it, 2);
            }
            auto end = std::chrono::high_resolution_clock::now();
            std::chrono::microseconds duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
            return Measurement{.nameOfType = NameOf<typename T::value_type>::name, .duration = duration};
        }
    };

}