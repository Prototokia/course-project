#include "firestormcard.hpp"
#include "entities/player.hpp"

#include <memory>
#include <string>

namespace cards
{

FireStormCard::FireStormCard()
    : BaseCard{ NAME, DESCRIPTION, CardType::eAttack, MANA_COST, VALUE }
{}

bool FireStormCard::ApplyEffect(entities::Player& player, std::span<combat::ITarget* const> targets)
{
    if (targets.empty())
    {
        return false;
    }

    bool hasValidTarget = false;

    for (auto* target : targets)
    {
        if (target != nullptr)
        {
            hasValidTarget = true;
            break;
        }
    }

    if (!hasValidTarget)
    {
        return false;
    }

    for (auto* target : targets)
    {
        if (target == nullptr)
        {
            continue;
        }

        DealDamage(player, *target, GetValue());
    }

    return true;
}

bool FireStormCard::ApplyUpgrade()
{
    const int newValue = GetValue() + UPGRADE_BONUS;

    SetValue(newValue);

    const std::string newDescription = std::string{ "Deals " } + std::to_string(newValue) + " damage to all enemies";

    SetTextAbility(newDescription);

    return true;
}

std::unique_ptr<BaseCard> FireStormCard::Clone() const
{
    return std::make_unique<FireStormCard>(*this);
}

std::string FireStormCard::Describe() const
{
    return BaseCard::Describe()
        + "\nEffect: Deals "
        + std::to_string(GetValue())
        + " damage to all enemies.";
}

}