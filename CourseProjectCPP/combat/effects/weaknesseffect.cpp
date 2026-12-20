#include "weaknesseffect.hpp"
#include "utils/percent.hpp"

namespace combat
{

WeaknessEffect::WeaknessEffect(DurationType durationType, int remainingTurns)
	: BaseEffect("Weakness", durationType, remainingTurns)
{}

void WeaknessEffect::Apply(EffectContext& context)
{
	if (context.trigger != EffectTrigger::eOutgoingDamage)
	{
		return;
	}

	if (context.amount <= 0)
	{
		return;
	}
	
	context.amount = utils::ScaleByPercent(context.amount, WEAKNESS_MODIFIER);
}

}