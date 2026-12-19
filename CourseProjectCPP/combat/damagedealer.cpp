#include "combat/damagedealer.hpp"

#include "combat/effectcontext.hpp"
#include "combat/effecttrigger.hpp"
#include "combat/ieffectreceiver.hpp"
#include "combat/itarget.hpp"

#include <stdexcept>

namespace combat
{
void DamageDealer::DealDamage(IEffectReceiver& source, ITarget& target, int amount) const
{
    if (amount < 0)
    {
        throw std::invalid_argument("Damage cannot be negative");
    }

    EffectContext outgoingContext{
        EffectTrigger::eOutgoingDamage,
        source,
        amount
    };

    source.ApplyEffects(outgoingContext);

    int finalDamage = outgoingContext.amount;

    if (auto* targetReceiver = dynamic_cast<IEffectReceiver*>(&target))
    {
        EffectContext incomingContext{
            EffectTrigger::eIncomingDamage,
            *targetReceiver,
            finalDamage
        };

        targetReceiver->ApplyEffects(incomingContext);
        finalDamage = incomingContext.amount;
    }

    target.TakeDamage(finalDamage);
}
}