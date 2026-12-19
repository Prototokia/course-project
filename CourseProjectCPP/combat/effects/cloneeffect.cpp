#include "cloneeffect.hpp"
#include "combat/effecttrigger.hpp"

namespace combat
{

CloneEffect::CloneEffect()
    : BaseEffect{ DurationType::eUntilCombatEnd, 0 }
{}

void CloneEffect::Apply(EffectContext& context)
{
    if (m_isConsumed || context.trigger != EffectTrigger::eIncomingDamage || context.amount <= 0)
    {
        return;
    }

    context.amount = 0;
    m_isConsumed = true;
}

}