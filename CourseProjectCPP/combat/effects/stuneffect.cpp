#include "combat/effects/stuneffect.hpp"

namespace combat
{

StunEffect::StunEffect(DurationType durationType, int remainingTurns)
    : BaseEffect("Stun", durationType, remainingTurns)
{}

void StunEffect::Apply(EffectContext& context)
{
    if (context.trigger != EffectTrigger::eActionCheck)
    {
        return;
    }

    context.canAct = false;
}

}