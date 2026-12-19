#include "animatedarmor.hpp"

#include "combat/intents/attackintent.hpp"
#include "combat/intents/blockintent.hpp"
#include "combat/intents/applyeffectintent.hpp"
#include "combat/intents/compositeintent.hpp"

#include "combat/effects/weaknesseffect.hpp"

#include <memory>
#include <utility>
#include <vector>

namespace entities
{

AnimatedArmor::AnimatedArmor()
    : Enemy{ "Animated Armor", HEALTH }
{
    AddIntent(std::make_unique<combat::BlockIntent>(BLOCK_AMOUNT));

    AddIntent(std::make_unique<combat::AttackIntent>(ATTACK_DAMAGE));

    AddIntent(std::make_unique<combat::AttackIntent>(HEAVY_ATTACK_DAMAGE));

    AddIntent(
        std::make_unique<combat::ApplyEffectIntent>(
            "Applies Weakness for 1 turn",
            []
            {
                return std::make_unique<combat::WeaknessEffect>(
                    combat::BaseEffect::DurationType::eTurns,
                    WEAKNESS_DURATION
                );
            }
        )
    );

    std::vector<std::unique_ptr<combat::IIntent>> counterattackIntents;

    counterattackIntents.push_back(std::make_unique<combat::AttackIntent>(ATTACK_DAMAGE));

    counterattackIntents.push_back(std::make_unique<combat::BlockIntent>(BLOCK_AMOUNT));

    AddIntent(std::make_unique<combat::CompositeIntent>(std::move(counterattackIntents)));
}

}