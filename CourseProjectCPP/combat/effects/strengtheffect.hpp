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

    void Apply(IEffectReceiver& target) override;

    void IncreaseStacks(std::int32_t amount);

    [[nodiscard]]
    std::int32_t GetStacks() const noexcept
    {
        return m_stacks;
    }
};

}

