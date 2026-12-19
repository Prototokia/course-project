#include "cometcard.hpp"
#include "entities/player.hpp"

#include <memory>
#include <string>

namespace cards
{

CometCard::CometCard()
    : BaseCard{ NAME, DESCRIPTION, CardType::eAttack, MANA_COST, VALUE }
{}

bool CometCard::ApplyEffect(entities::Player& player, combat::ITarget& target)
{
    DealDamage(player, target, GetValue());

    return true;
}

bool CometCard::ApplyUpgrade()
{
    const int newValue = GetValue() + UPGRADE_BONUS;

    SetValue(newValue);

    const std::string newDescription = std::string{ "Deals " } + std::to_string(newValue) + " damage";

    SetTextAbility(newDescription);

    return true;
}

std::unique_ptr<BaseCard> CometCard::Clone() const
{
    return std::make_unique<CometCard>(*this);
}

std::string CometCard::Describe() const
{
    return BaseCard::Describe()
        + "\nEffect: Deals "
        + std::to_string(GetValue())
        + " damage.";
}

}