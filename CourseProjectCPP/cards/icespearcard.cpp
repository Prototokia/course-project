#include "icespearcard.hpp"

#include "entities/player.hpp"
#include "entities/enemy.hpp"
#include "combat/effects/vulnerableeffect.hpp"

#include <memory>
#include <string>

namespace cards
{

IceSpearCard::IceSpearCard()
    : BaseCard{ NAME, DESCRIPTION, CardType::eAttack, MANA_COST, VALUE }
{}

bool IceSpearCard::ApplyEffect(entities::Player& player, combat::ITarget& target)
{
    auto* enemy = dynamic_cast<entities::Enemy*>(&target);

    if (enemy == nullptr)
    {
        return false;
    }

    DealDamage(player, target, GetValue());

    enemy->AddEffect(
        std::make_unique<combat::VulnerableEffect>(
            combat::BaseEffect::DurationType::eTurns,
            VULNERABLE_DURATION
        )
    );

    return true;
}

bool IceSpearCard::ApplyUpgrade()
{
    const int newValue = GetValue() + UPGRADE_BONUS;

    SetValue(newValue);

    const std::string newDescription =
        std::string{ "Deals " } + std::to_string(newValue)
        + " damage and applies Vulnerable for "
        + std::to_string(VULNERABLE_DURATION) + " turns";

    SetTextAbility(newDescription);

    return true;
}

std::unique_ptr<BaseCard> IceSpearCard::Clone() const
{
    return std::make_unique<IceSpearCard>(*this);
}

std::string IceSpearCard::Describe() const
{
    return BaseCard::Describe()
        + "\nEffect: Deals "
        + std::to_string(GetValue())
        + " damage and applies Vulnerable for "
        + std::to_string(VULNERABLE_DURATION)
        + " turns.";
}

}