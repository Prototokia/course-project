#include "doomstarscard.hpp"

#include "entities/player.hpp"
#include "combat/effectcontext.hpp"
#include "combat/effecttrigger.hpp"

#include <memory>
#include <string>

namespace cards
{

DoomStarsCard::DoomStarsCard()
    : BaseCard{ NAME, DESCRIPTION, CardType::eAttack, MANA_COST, VALUE }
{}

bool DoomStarsCard::ApplyEffect(entities::Player& player, std::span<combat::ITarget* const> targets)
{
    if (targets.size() != 1 || targets.front() == nullptr)
    {
        return false;
    }

    DealDamage(player, *targets.front(), GetValue());

    combat::EffectContext selfDamageContext{
        combat::EffectTrigger::eIncomingDamage,
        player,
        SELF_DAMAGE
    };

    player.ApplyEffects(selfDamageContext);
    player.TakeDamage(selfDamageContext.amount);

    return true;
}

bool DoomStarsCard::ApplyUpgrade()
{
    const int newValue = GetValue() + UPGRADE_BONUS;

    SetValue(newValue);

    const std::string newDescription =
        std::string{ "Deals " } + std::to_string(newValue)
        + " damage to an enemy and " + std::to_string(SELF_DAMAGE)
        + " damage to yourself";

    SetTextAbility(newDescription);

    return true;
}

std::unique_ptr<BaseCard> DoomStarsCard::Clone() const
{
    return std::make_unique<DoomStarsCard>(*this);
}

std::string DoomStarsCard::Describe() const
{
    return BaseCard::Describe()
        + "\nEffect: Deals "
        + std::to_string(GetValue())
        + " damage to an enemy and "
        + std::to_string(SELF_DAMAGE)
        + " damage to yourself.";
}

}