#include "finalboss.hpp"

#include "combat/intents/attackintent.hpp"
#include "combat/intents/blockintent.hpp"
#include "combat/intents/applyeffectintent.hpp"
#include "combat/intents/compositeintent.hpp"

#include "combat/effects/weaknesseffect.hpp"
#include "combat/effects/vulnerableeffect.hpp"
#include "combat/effects/stuneffect.hpp"

#include <memory>
#include <utility>

namespace entities
{

FinalBoss::FinalBoss()
    : Enemy{ "Forty-Second Apostle", HEALTH }
{
    auto curseIntent = std::make_unique<combat::CompositeIntent>();

    curseIntent->AddIntent(std::make_unique<combat::ApplyEffectIntent>(
            "Applies Weakness for 2 turns",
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
            "Applies Vulnerable for 2 turns",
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

    auto lastLessonIntent = std::make_unique<combat::CompositeIntent>();

    lastLessonIntent->AddIntent(std::make_unique<combat::AttackIntent>(LAST_LESSON_DAMAGE));

    lastLessonIntent->AddIntent(std::make_unique<combat::BlockIntent>(LAST_LESSON_BLOCK));

    AddIntent(std::move(lastLessonIntent));

    AddIntent(std::make_unique<combat::BlockIntent>(HOLY_DEFENSE_BLOCK));

    AddIntent(std::make_unique<combat::AttackIntent>(JUDGMENT_DAMAGE));

    auto punishmentIntent = std::make_unique<combat::CompositeIntent>();

    punishmentIntent->AddIntent(std::make_unique<combat::AttackIntent>(PUNISHMENT_DAMAGE));

    punishmentIntent->AddIntent(std::make_unique<combat::ApplyEffectIntent>(
            "Applies Stun for 1 turn",
            []
            {
                return std::make_unique<combat::StunEffect>(
                    combat::BaseEffect::DurationType::eTurns,
                    STUN_DURATION
                );
            }
        )
    );

    AddIntent(std::move(punishmentIntent));
}

}