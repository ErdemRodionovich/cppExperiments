#include <dependency_injection/RelativeFunctionality.h>
#include <utility>

namespace Check
{

    class RelativeFunctionalityImpl
    {
    public:
        RelativeFunctionalityImpl() {}
        ~RelativeFunctionalityImpl() noexcept {}
        RelativeFunctionalityImpl(const RelativeFunctionalityImpl &other) : m_v{other.m_v}
        {
        }
        RelativeFunctionalityImpl &operator=(const RelativeFunctionalityImpl &other)
        {
            m_v = other.m_v;
            return *this;
        }
        RelativeFunctionalityImpl(RelativeFunctionalityImpl &&other) noexcept : m_v{std::move(other.m_v)}
        {
        }
        RelativeFunctionalityImpl &operator=(RelativeFunctionalityImpl &&other) noexcept
        {
            std::swap(m_v, other.m_v);
            return *this;
        }

        int calc()
        {
            return ++m_v;
        }

        int mul(int v)
        {
            m_v *= v;
            return m_v;
        }

    private:
        int m_v{0};
    };

    RelativeFunctionality::RelativeFunctionality() : m_impl{std::make_unique<RelativeFunctionalityImpl>()} {}

    RelativeFunctionality::~RelativeFunctionality() noexcept
    {
    }
    RelativeFunctionality::RelativeFunctionality(const RelativeFunctionality &other) : m_impl{(other.m_impl) ? std::make_unique<RelativeFunctionalityImpl>(*other.m_impl) : std::make_unique<RelativeFunctionalityImpl>()}
    {
    }
    RelativeFunctionality &RelativeFunctionality::operator=(const RelativeFunctionality &other)
    {
        if (other.m_impl)
        {
            m_impl = std::make_unique<RelativeFunctionalityImpl>(*other.m_impl);
        }
        return *this;
    }
    RelativeFunctionality::RelativeFunctionality(RelativeFunctionality &&other) noexcept
    {
        if (other.m_impl)
        {
            std::swap(m_impl, other.m_impl);
        }
    }
    RelativeFunctionality &RelativeFunctionality::operator=(RelativeFunctionality &&other) noexcept
    {
        if (other.m_impl)
        {
            std::swap(m_impl, other.m_impl);
        }
        return *this;
    }

    int RelativeFunctionality::calc()
    {
        return m_impl->calc();
    }

    int RelativeFunctionality::mul(int v)
    {
        return m_impl->mul(v);
    }
}