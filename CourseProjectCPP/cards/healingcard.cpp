#include "healingcard.hpp"
#include "entities/player.hpp"

#include <memory>
#include <string>

namespace cards
{

HealingCard::HealingCard()
    : BaseCard{ NAME, DESCRIPTION, CardType::eTalent, MANA_COST, VALUE }
{}

bool HealingCard::ApplyEffect(entities::Player& player, std::span<combat::ITarget* const> targets)
{
    player.Heal(GetValue());

    return true;
}

bool HealingCard::ApplyUpgrade()
{
    const int newValue = GetValue() + UPGRADE_BONUS;

    SetValue(newValue);

    const std::string newDescription =
        std::string{ "Restore " } + std::to_string(newValue) + " health";

    SetTextAbility(newDescription);

    return true;
}

std::unique_ptr<BaseCard> HealingCard::Clone() const
{
    return std::make_unique<HealingCard>(*this);
}

std::string HealingCard::Describe() const
{
    return BaseCard::Describe()
        + "\nEffect: Restore "
        + std::to_string(GetValue())
        + " health.";
}

}