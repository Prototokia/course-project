#include "barriercard.hpp"
#include "entities/player.hpp"

#include <memory>
#include <string>

namespace cards
{

BarrierCard::BarrierCard()
    : BaseCard{ NAME, DESCRIPTION, CardType::eSkill, MANA_COST, VALUE }
{}

bool BarrierCard::ApplyEffect(entities::Player& player, std::span<combat::ITarget* const> targets)
{
    player.GainBlock(GetValue());

    return true;
}

bool BarrierCard::ApplyUpgrade()
{
    const int newBlock = GetValue() + UPGRADE_BONUS;

    SetValue(newBlock);

    const std::string newDescription = std::string{ "Gain " } + std::to_string(newBlock) + " block";

    SetTextAbility(newDescription);

    return true;
}

std::unique_ptr<BaseCard> BarrierCard::Clone() const
{
    return std::make_unique<BarrierCard>(*this);
}

std::string BarrierCard::Describe() const
{
    return Header()
        + "\nAbility: " + std::string(GetTextAbility())
        + "\nEffect: Grants "
        + std::to_string(GetValue())
        + " block.";
}

}