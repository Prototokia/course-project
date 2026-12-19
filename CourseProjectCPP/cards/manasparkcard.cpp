#include "manasparkcard.hpp"

#include "entities/player.hpp"

#include <memory>
#include <string>

namespace cards
{

ManaSparkCard::ManaSparkCard()
    : BaseCard{ NAME, DESCRIPTION, CardType::eSkill, MANA_COST, VALUE }
{}

bool ManaSparkCard::ApplyEffect(entities::Player& player, std::span<combat::ITarget* const> targets)
{
    player.GainMana(GetValue());

    return true;
}

bool ManaSparkCard::ApplyUpgrade()
{
    const int newMana = GetValue() + UPGRADE_BONUS;

    SetValue(newMana);

    const std::string newDescription = std::string{ "Gain " } + std::to_string(newMana) + " mana this turn";

    SetTextAbility(newDescription);

    return true;
}

std::unique_ptr<BaseCard> ManaSparkCard::Clone() const
{
    return std::make_unique<ManaFlashCard>(*this);
}

std::string ManaSparkCard::Describe() const
{
    return BaseCard::Describe()
        + "\nEffect: Gain "
        + std::to_string(GetValue())
        + " mana this turn.";
}

}