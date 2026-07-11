#include "HierarchicalFunctionality.h"

#include <utility>

namespace Check
{

    std::unique_ptr<IFunctionality> IFunctionality::create()
    {
        return std::make_unique<HierarchicalFunctionality>();
    }

    HierarchicalFunctionality::HierarchicalFunctionality() {}

    HierarchicalFunctionality::HierarchicalFunctionality(int v) : m_v{v}
    {
    }

    HierarchicalFunctionality::HierarchicalFunctionality(const HierarchicalFunctionality &other) : m_v{other.m_v}
    {
    }
    HierarchicalFunctionality &HierarchicalFunctionality::operator=(const HierarchicalFunctionality &other)
    {
        m_v = other.m_v;
        return *this;
    }
    HierarchicalFunctionality::HierarchicalFunctionality(HierarchicalFunctionality &&other) noexcept
    {
        std::swap(other.m_v, m_v);
    }
    HierarchicalFunctionality &HierarchicalFunctionality::operator=(HierarchicalFunctionality &&other) noexcept
    {
        std::swap(other.m_v, m_v);
        return *this;
    }
    HierarchicalFunctionality::~HierarchicalFunctionality() noexcept
    {
    }
    int HierarchicalFunctionality::calc()
    {
        return ++m_v;
    }
    int HierarchicalFunctionality::mul(int v)
    {
        m_v *= v;
        return m_v;
    }
}