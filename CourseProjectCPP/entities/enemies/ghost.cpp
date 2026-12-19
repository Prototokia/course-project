#include "ghost.hpp"

#include "combat/intents/attackintent.hpp"
#include "combat/intents/applyeffectintent.hpp"
#include "combat/intents/blockintent.hpp"
#include "combat/effects/vulnerableeffect.hpp"

#include <memory>

namespace entities
{

Ghost::Ghost()
    : Enemy{ "Ghost", HEALTH }
{
    AddIntent(
        std::make_unique<combat::ApplyEffectIntent>(
            "Applies Vulnerable for 2 turns",
            []
            {
                return std::make_unique<combat::VulnerableEffect>(
                    combat::BaseEffect::DurationType::eTurns,
                    VULNERABLE_DURATION
                );
            }
        )
    );

    AddIntent(std::make_unique<combat::AttackIntent>(ATTACK_DAMAGE));

    AddIntent(std::make_unique<combat::BlockIntent>(BLOCK_AMOUNT));
}

}