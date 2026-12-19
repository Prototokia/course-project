#pragma once

#include "combat/baseeffect.hpp"

namespace combat
{

class WeaknessEffect final : public BaseEffect
{
private:
	static constexpr double WEAKNESS_MODIFIER = 75.0;
public:
	WeaknessEffect(DurationType durationType, int remainingTurns);

	void Apply(EffectContext& context) override;
};

}