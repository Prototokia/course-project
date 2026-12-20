#include "vulnerableeffect.hpp"
#include "utils/percent.hpp"

namespace combat
{

VulnerableEffect::VulnerableEffect(DurationType durationType, int remainingTurns)
    : BaseEffect("Vulnerable", durationType, remainingTurns)
{}

void VulnerableEffect::Apply(EffectContext& context)
{
    if (context.trigger != EffectTrigger::eIncomingDamage)
    {
        return;
    }

    if (context.amount <= 0)
    {
        return;
    }

    context.amount = utils::ScaleByPercent(context.amount, VULNERABLE_MODIFIER);
}

}