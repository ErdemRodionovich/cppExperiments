#ifndef HIERARCHICAL_FUNCTIONALITY_H
#define HIERARCHICAL_FUNCTIONALITY_H

#include <dependency_injection/IFunctionality.h>

namespace Check
{

    class HierarchicalFunctionality final : public virtual IFunctionality
    {
    public:
        HierarchicalFunctionality();
        explicit HierarchicalFunctionality(int v);
        HierarchicalFunctionality(const HierarchicalFunctionality &other);
        HierarchicalFunctionality &operator=(const HierarchicalFunctionality &other);
        HierarchicalFunctionality(HierarchicalFunctionality &&other) noexcept;
        HierarchicalFunctionality &operator=(HierarchicalFunctionality &&other) noexcept;
        ~HierarchicalFunctionality() noexcept;

        int calc() override;
        int mul(int v) override;

    private:
        int m_v{0};
    };

}

#endif