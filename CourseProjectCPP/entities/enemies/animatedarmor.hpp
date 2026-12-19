#pragma once

#include "entities/enemy.hpp"

namespace entities
{

class AnimatedArmor final : public Enemy
{
private:
    static constexpr auto HEALTH = 45;
    static constexpr auto BLOCK_AMOUNT = 12;

    static constexpr auto ATTACK_DAMAGE = 8;
    static constexpr auto HEAVY_ATTACK_DAMAGE = 12;

    static constexpr auto WEAKNESS_DURATION = 1;

public:
    AnimatedArmor();
};

}
