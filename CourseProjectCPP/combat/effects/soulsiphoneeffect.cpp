#include "combat/effects/soulsiphoneeffect.hpp"

#include "combat/effecttrigger.hpp"
#include "entities/player.hpp"

#include <stdexcept>

namespace combat
{

SoulSiphonEffect::SoulSiphonEffect(int manaPerTurn, int healthCost)
    : BaseEffect{ "Soul Siphon", DurationType::eUntilCombatEnd, 0}
    , m_manaPerTurn{ manaPerTurn }
    , m_healthCost{ healthCost }
{
    if (manaPerTurn <= 0 || healthCost <= 0)
    {
        throw std::invalid_argument("Mana gain and health cost must be positive.");
    }
}

void SoulSiphonEffect::Apply(EffectContext& context)
{
    if (context.trigger != EffectTrigger::eTurnStart)
    {
        return;
    }

    auto* player = dynamic_cast<entities::Player*>(&context.receiver);

    if (player == nullptr)
    {
        throw std::logic_error("Soul Siphon effect requires a player.");
    }

    player->GainMana(m_manaPerTurn);

    EffectContext damageContext{
        EffectTrigger::eIncomingDamage,
        *player,
        m_healthCost
    };

    player->ApplyEffects(damageContext);
    player->TakeDamage(damageContext.amount);
}

}