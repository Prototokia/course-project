#include "skeleton.hpp"

#include "combat/intents/attackintent.hpp"

#include <memory>

namespace entities
{

Skeleton::Skeleton()
    : Enemy{ "Skeleton", HEALTH }
{
    AddIntent(std::make_unique<combat::AttackIntent>(QUICK_ATTACK_DAMAGE));

    AddIntent(std::make_unique<combat::AttackIntent>(HEAVY_ATTACK_DAMAGE));
}

}