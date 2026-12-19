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

    void Apply(IEffectReceiver& target, combat::EffectTrigger trigger) override;

    void IncreaseStacks(int amount);

    [[nodiscard]]
    int GetStacks() const noexcept
    {
        return m_stacks;
    }
};

}

