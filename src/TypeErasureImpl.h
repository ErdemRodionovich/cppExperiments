#include "dependency_injection/TypeErasureFunctionality.h"
#include <NameOf.h>
#include "CalculatorCaller.h"
#include "CalculatorWithCalc.h"

namespace Check
{

    template <typename T>
    class TypeErasureCaller final : public virtual TypeErasureFunctionality
    {
    public:
        TypeErasureCaller(T worker = {}) : m_worker{std::move(worker)}
        {
        }

        TypeErasureCaller(const TypeErasureCaller &other) : m_worker{other.m_worker} {}
        TypeErasureCaller(TypeErasureCaller &&other) : m_worker{std::move(other.m_worker)} {}

        TypeErasureCaller &operator=(const TypeErasureCaller &other)
        {
            m_worker = other.m_worker;
            return *this;
        }
        TypeErasureCaller &operator=(TypeErasureCaller &&other)
        {
            m_worker = std::move(other.m_worker);
            return *this;
        }

        std::unique_ptr<TypeErasureFunctionality> clone() override
        {
            return std::make_unique<std::remove_cvref_t<decltype(*this)>>(*this);
        }

        int calc() override
        {
            return Check::calc(m_worker);
        }

        int mul(int v) override
        {
            return Check::mul(m_worker, v);
        }

    private:
        T m_worker;
    };

    using TypeErasureImpl = TypeErasureCaller<CalculatorWithCalc>;

    std::unique_ptr<TypeErasureFunctionality> TypeErasureFunctionality::create()
    {
        return std::make_unique<TypeErasureImpl>();
    }

}

DefineNameOf(Check::TypeErasureImpl);