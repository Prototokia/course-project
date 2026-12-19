#pragma once

#include "combat/baseeffect.hpp"

namespace combat
{

class WeaknessEffect final : public BaseEffect
{
public:
	WeaknessEffect(DurationType durationType, int remainingTurns);

	void Apply(IEffectReceiver& target, combat::EffectTrigger trigger) override;
};

}