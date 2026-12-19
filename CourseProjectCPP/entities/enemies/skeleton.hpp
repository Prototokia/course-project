#pragma once

#include "entities/enemy.hpp"

namespace entities
{

class Skeleton final : public Enemy
{
private:
    static constexpr auto HEALTH = 28;
    static constexpr auto QUICK_ATTACK_DAMAGE = 5;
    static constexpr auto HEAVY_ATTACK_DAMAGE = 10;

public:
    Skeleton();
};

}
