#include "fractalcard.hpp"

#include "entities/player.hpp"
#include "combat/ieffectreceiver.hpp"
#include "combat/effects/weaknesseffect.hpp"

#include <memory>
#include <string>

namespace cards
{

FractalCard::FractalCard()
    : BaseCard{ NAME, DESCRIPTION, CardType::eSkill, MANA_COST, VALUE }
{}

bool FractalCard::ApplyEffect(entities::Player& player, std::span<combat::ITarget* const> targets)
{
    player.GainBlock(GetValue());

    for (auto* target : targets)
    {
        if (target == nullptr)
        {
            continue;
        }

        auto* effectReceiver = dynamic_cast<combat::IEffectReceiver*>(target);

        if (effectReceiver == nullptr)
        {
            continue;
        }

        effectReceiver->AddEffect(
            std::make_unique<combat::WeaknessEffect>(
                combat::BaseEffect::DurationType::eTurns,
                WEAKNESS_DURATION
            )
        );
    }

    return true;
}

bool FractalCard::ApplyUpgrade()
{
    const int newValue = GetValue() + UPGRADE_BONUS;

    SetValue(newValue);

    const std::string newDescription =
        std::string{ "Gain " } + std::to_string(newValue)
        + " block and apply Weakness to all enemies for "
        + std::to_string(WEAKNESS_DURATION) + " turn";

    SetTextAbility(newDescription);

    return true;
}

std::unique_ptr<BaseCard> FractalCard::Clone() const
{
    return std::make_unique<FractalCard>(*this);
}

std::string FractalCard::Describe() const
{
    return BaseCard::Describe()
        + "\nEffect: Gain "
        + std::to_string(GetValue())
        + " block and apply Weakness to all enemies for "
        + std::to_string(WEAKNESS_DURATION)
        + " turn.";
}
}