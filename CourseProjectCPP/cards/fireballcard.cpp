#include "fireballcard.hpp"
#include "entities/player.hpp"

#include <memory>
#include <string>

namespace cards
{

FireballCard::FireballCard()
    : BaseCard{ NAME, DESCRIPTION, CardType::eAttack, MANA_COST, VALUE }
{}

bool FireballCard::ApplyEffect(entities::Player& player, combat::ITarget& target)
{
    DealDamage(player, target, GetValue());

    return true;
}

bool FireballCard::ApplyUpgrade()
{
    const int newDamage = GetValue() + UPGRADE_BONUS;

    SetValue(newDamage);

    const std::string newDescription = std::string{ "Deals " } + std::to_string(newDamage) + " damage";

    SetTextAbility(newDescription);

    return true;
}

std::unique_ptr<BaseCard> FireballCard::Clone() const
{
    return std::make_unique<FireballCard>(*this);
}

std::string FireballCard::Describe() const
{
    return BaseCard::Describe()
        + "\nEffect: Deals "
        + std::to_string(GetValue())
        + " damage.";
}

}