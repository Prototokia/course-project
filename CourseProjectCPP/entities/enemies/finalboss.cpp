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
#include <vector>

namespace entities
{

FinalBoss::FinalBoss()
    : Enemy{ "Forty-Second Apostle", HEALTH }
{

    std::vector<std::unique_ptr<combat::IIntent>> curseIntents;

    curseIntents.push_back(std::make_unique<combat::ApplyEffectIntent>(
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

    curseIntents.push_back(std::make_unique<combat::ApplyEffectIntent>(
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

    AddIntent(std::make_unique<combat::CompositeIntent>(std::move(curseIntents)));

    std::vector<std::unique_ptr<combat::IIntent>> lastLessonIntents;

    lastLessonIntents.push_back(std::make_unique<combat::AttackIntent>(LAST_LESSON_DAMAGE));

    lastLessonIntents.push_back(std::make_unique<combat::BlockIntent>(LAST_LESSON_BLOCK));

    AddIntent(std::make_unique<combat::CompositeIntent>(std::move(lastLessonIntents)));

    AddIntent(std::make_unique<combat::BlockIntent>(HOLY_DEFENSE_BLOCK));

    AddIntent(std::make_unique<combat::AttackIntent>(JUDGMENT_DAMAGE));

    std::vector<std::unique_ptr<combat::IIntent>> punishmentIntents;

    punishmentIntents.push_back(std::make_unique<combat::AttackIntent>(PUNISHMENT_DAMAGE));

    punishmentIntents.push_back(std::make_unique<combat::ApplyEffectIntent>(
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

    AddIntent(std::make_unique<combat::CompositeIntent>(std::move(punishmentIntents)));
}

}