#pragma once

#include "combat/baseeffect.hpp"

namespace combat
{

class StrengthEffect final : public BaseEffect
{
private:
	int m_stacks{ 0 };
public:
	StrengthEffect(DurationType durationType, int remainingTurns, int stacks);

    void Apply(EffectContext& context) override;

    void IncreaseStacks(int amount);

    [[nodiscard]]
    int GetStacks() const noexcept
    {
        return m_stacks;
    }

    std::string Describe() const override
    {
        return "Strength x" + std::to_string(m_stacks);
    }
};

}

