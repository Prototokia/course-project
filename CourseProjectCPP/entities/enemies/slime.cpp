#include "slime.hpp"

#include "combat/intents/attackintent.hpp"
#include "combat/intents/applyeffectintent.hpp"
#include "combat/effects/weaknesseffect.hpp"

#include <memory>

namespace entities
{

Slime::Slime()
    : Enemy{ "Slime", HEALTH }
{
    AddIntent(std::make_unique<combat::AttackIntent>(ATTACK_DAMAGE));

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
}

}