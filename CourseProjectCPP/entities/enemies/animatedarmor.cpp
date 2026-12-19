#include "animatedarmor.hpp"

#include "combat/intents/attackintent.hpp"
#include "combat/intents/blockintent.hpp"
#include "combat/intents/applyeffectintent.hpp"
#include "combat/intents/compositeintent.hpp"

#include "combat/effects/weaknesseffect.hpp"

#include <memory>
#include <utility>

namespace entities
{

AnimatedArmor::AnimatedArmor()
    : Enemy{ "Animated Armor", HEALTH }
{
    AddIntent(std::make_unique<combat::BlockIntent>(BLOCK_AMOUNT));

    AddIntent(std::make_unique<combat::AttackIntent>(ATTACK_DAMAGE));

    AddIntent(std::make_unique<combat::AttackIntent>(HEAVY_ATTACK_DAMAGE));

    AddIntent(std::make_unique<combat::ApplyEffectIntent>(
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

    auto counterattackIntent = std::make_unique<combat::CompositeIntent>();

    counterattackIntent->AddIntent(std::make_unique<combat::AttackIntent>(ATTACK_DAMAGE));

    counterattackIntent->AddIntent(std::make_unique<combat::BlockIntent>(BLOCK_AMOUNT));

    AddIntent(std::move(counterattackIntent));
}

}