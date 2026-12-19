#pragma once

#include "combat/baseeffect.hpp"

namespace combat
{

class VulnerableEffect final : public BaseEffect
{
public:
	VulnerableEffect(DurationType durationType, int remainingTurns);


	void Apply(IEffectReceiver& target, combat::EffectTrigger trigger) override;
};

}