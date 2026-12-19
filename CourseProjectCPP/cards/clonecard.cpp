#include "clonecard.hpp"
#include "entities/player.hpp"
#include "combat/effects/cloneeffect.hpp"

#include <memory>
#include <string>

namespace cards
{

CloneCard::CloneCard()
    : BaseCard{ NAME, DESCRIPTION, CardType::eTalent, MANA_COST, VALUE }
{}

bool CloneCard::ApplyEffect(entities::Player& player, std::span<combat::ITarget* const> targets)
{
    player.AddEffect(std::make_unique<combat::CloneEffect>());

    return true;
}

bool CloneCard::ApplyUpgrade()
{
    const int newCost = GetCost() - UPGRADE_COST_REDUCTION;

    SetCost(newCost);

    return true;
}

std::unique_ptr<BaseCard> CloneCard::Clone() const
{
    return std::make_unique<CloneCard>(*this);
}

std::string CloneCard::Describe() const
{
    return BaseCard::Describe() + "\nEffect: Prevents the next instance of incoming damage.";
}

}