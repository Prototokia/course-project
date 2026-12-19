#include "skillfulbarriercard.hpp"
#include "entities/player.hpp"

#include <memory>
#include <string>

namespace cards
{

SkillfulBarrierCard::SkillfulBarrierCard()
    : BaseCard{ NAME, DESCRIPTION, CardType::eSkill, MANA_COST, VALUE }
{}

bool SkillfulBarrierCard::ApplyEffect(entities::Player& player, std::span<combat::ITarget* const> targets)
{
    player.GainBlock(GetValue());

    for (int i = 0; i < CARDS_TO_DRAW; ++i)
    {
        if (!player.DrawCard())
        {
            break;
        }
    }

    return true;
}

bool SkillfulBarrierCard::ApplyUpgrade()
{
    const int newValue = GetValue() + UPGRADE_BONUS;

    SetValue(newValue);

    const std::string newDescription =
        std::string{ "Gain " } + std::to_string(newValue)
        + " block and draw " + std::to_string(CARDS_TO_DRAW) + " card";

    SetTextAbility(newDescription);

    return true;
}

std::unique_ptr<BaseCard> SkillfulBarrierCard::Clone() const
{
    return std::make_unique<SkillfulBarrierCard>(*this);
}

std::string SkillfulBarrierCard::Describe() const
{
    return BaseCard::Describe()
        + "\nEffect: Gain "
        + std::to_string(GetValue())
        + " block and draw "
        + std::to_string(CARDS_TO_DRAW)
        + " card.";
}

}