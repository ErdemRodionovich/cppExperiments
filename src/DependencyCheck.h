#pragma once

#include <dependency_injection/IFunctionality.h>
#include <dependency_injection/RelativeFunctionality.h>
#include <dependency_injection/CRTP_Functionality.h>
#include <dependency_injection/TypeErasureFunctionality.h>
#include <dependency_injection/FunctionPointers.h>
#include "CalculatorCaller.h"
#include <vector>
#include <chrono>
#include <functional>

namespace Check
{

    template <typename TypeErasure, typename CRTP_Derived, HasCalc CalculatorViaConcept, typename std::enable_if_t<std::is_base_of_v<CRTP_Base<CRTP_Derived>, CRTP_Derived>, bool> = true>
    class Checker
    {
    public:
        Checker(std::function<std::function<int()>()> lambdaCreator)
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
                m_lambdas.push_back(lambdaCreator());
            }
        }

        void measure()
        {
            measureOnCollection(m_relative);
            measureOnCollection(m_ifunc);
            measureOnCollection(m_crtp);
            measureOnCollection(m_conc);
            measureOnCollection(m_typeErasure);
            measureOnCollection(m_typeErasureByPtr);
            measureOnCollection(m_functionPointers);
            measureOnCollection(m_lambdas);
        }

    private:
        std::vector<std::unique_ptr<IFunctionality>> m_ifunc;
        std::vector<CRTP_Derived> m_crtp;
        std::vector<RelativeFunctionality> m_relative;
        std::vector<CalculatorViaConcept> m_conc;
        std::vector<TypeErasure> m_typeErasure;
        std::vector<std::unique_ptr<TypeErasureFunctionality>> m_typeErasureByPtr;
        std::vector<std::unique_ptr<FunctionPointersFunctionality>> m_functionPointers;
        std::vector<std::function<int()>> m_lambdas;
        int m_count{1000000};

        template <typename T>
        void measureOnCollection(T &collection)
        {
            auto start = std::chrono::high_resolution_clock::now();
            for (auto &it : collection)
            {
                calc(it);
            }
            auto end = std::chrono::high_resolution_clock::now();
            std::cout << "Collection of " << collection.size() << " of " << NameOf<typename T::value_type>::name << " took " << std::chrono::duration_cast<std::chrono::microseconds>(end - start) << "\n";
        }
    };

}