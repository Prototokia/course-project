#include "witch.hpp"

#include "combat/intents/attackintent.hpp"
#include "combat/intents/applyeffectintent.hpp"
#include "combat/intents/blockintent.hpp"
#include "combat/intents/compositeintent.hpp"

#include "combat/effects/weaknesseffect.hpp"
#include "combat/effects/vulnerableeffect.hpp"

#include <memory>
#include <utility>

namespace entities
{

Witch::Witch()
    : Enemy{ "Witch", HEALTH }
{
    AddIntent(std::make_unique<combat::AttackIntent>(ATTACK_DAMAGE));

    auto curseIntent = std::make_unique<combat::CompositeIntent>();

    curseIntent->AddIntent(std::make_unique<combat::ApplyEffectIntent>(
            "Applies Weakness for 1 turn",
            []
            {
                return std::make_unique<combat::WeaknessEffect>(
                    combat::BaseEffect::DurationType::eTurns,
                    CURSE_DURATION
                );
            }
        )
    );

    curseIntent->AddIntent(std::make_unique<combat::ApplyEffectIntent>(
            "Applies Vulnerable for 1 turn",
            []
            {
                return std::make_unique<combat::VulnerableEffect>(
                    combat::BaseEffect::DurationType::eTurns,
                    CURSE_DURATION
                );
            }
        )
    );

    AddIntent(std::move(curseIntent));

    AddIntent(std::make_unique<combat::BlockIntent>(BLOCK_AMOUNT));
}

}