#pragma once

#include "combat/baseeffect.hpp"

namespace combat
{

class CloneEffect final : public BaseEffect
{
private:
    bool m_isConsumed{ false };

public:
    CloneEffect();

    void Apply(EffectContext& context) override;

    [[nodiscard]]
    bool IsConsumed() const noexcept
    {
        return m_isConsumed;
    }

    std::string Describe() const override
    {
        return m_isConsumed ? "Clone (consumed)" : "Clone (ready)";
    }
};

}
