#include "soulsiphonecard.hpp"

#include "entities/player.hpp"
#include "combat/effects/soulsiphoneeffect.hpp"

#include <memory>
#include <string>

namespace cards
{

SoulSiphonCard::SoulSiphonCard()
    : BaseCard{ NAME, DESCRIPTION, CardType::eTalent, MANA_COST, VALUE }
{}

bool SoulSiphonCard::ApplyEffect(entities::Player& player, std::span<combat::ITarget* const>)
{
    player.AddEffect(
        std::make_unique<combat::SoulSiphonEffect>(
            GetValue(),
            HEALTH_COST
        )
    );

    return true;
}

bool SoulSiphonCard::ApplyUpgrade()
{
    const int newValue = GetValue() + UPGRADE_BONUS;

    SetValue(newValue);

    const std::string newDescription =
        std::string{ "Gain " } + std::to_string(newValue)
        + " mana and lose " + std::to_string(HEALTH_COST)
        + " HP at the start of each turn";

    SetTextAbility(newDescription);

    return true;
}

std::unique_ptr<BaseCard> SoulSiphonCard::Clone() const
{
    return std::make_unique<SoulSiphonCard>(*this);
}

std::string SoulSiphonCard::Describe() const
{
    return BaseCard::Describe()
        + "\nEffect: Gain "
        + std::to_string(GetValue())
        + " mana and lose "
        + std::to_string(HEALTH_COST)
        + " HP at the start of each turn.";
}

}