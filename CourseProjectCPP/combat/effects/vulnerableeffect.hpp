#pragma once

#include "combat/baseeffect.hpp"

namespace combat
{

class VulnerableEffect final : public BaseEffect
{
private:
	static constexpr double VULNERABLE_MODIFIER = 125.0;

public:
	VulnerableEffect(DurationType durationType, int remainingTurns);


	void Apply(EffectContext& context) override;
};

}