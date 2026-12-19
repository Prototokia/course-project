#include "magicintuitioncard.hpp"
#include "entities/player.hpp"
#include "combat/effects/drawcardperturneffect.hpp"

#include <memory>
#include <string>

namespace cards
{
MagicIntuitionCard::MagicIntuitionCard()
    : BaseCard{NAME, DESCRIPTION, CardType::eTalent, MANA_COST, VALUE}
{}

bool MagicIntuitionCard::ApplyEffect(entities::Player& player, std::span<combat::ITarget* const> targets)
{
    player.AddEffect(std::make_unique<combat::DrawCardPerTurnEffect>(GetValue()));

    return true;
}

bool MagicIntuitionCard::ApplyUpgrade()
{
    const int newCost = GetCost() - UPGRADE_COST_REDUCTION;
    const int newValue = GetValue() + UPGRADE_DRAW_BONUS;

    SetCost(newCost);
    SetValue(newValue);

    const std::string newDescription = std::string{ "Draw " } + std::to_string(newValue)
        + (newValue == 1 ? " additional card at the start of each turn" : " additional cards at the start of each turn");

    SetTextAbility(newDescription);

    return true;
}

std::unique_ptr<BaseCard> MagicIntuitionCard::Clone() const
{
    return std::make_unique<MagicIntuitionCard>(*this);
}

std::string MagicIntuitionCard::Describe() const
{
    return BaseCard::Describe()
        + "\nEffect: Draw "
        + std::to_string(GetValue())
        + (GetValue() == 1 ? " additional card at the start of each turn." : " additional cards at the start of each turn.");
}

}