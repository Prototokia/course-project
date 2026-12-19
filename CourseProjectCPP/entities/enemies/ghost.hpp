#pragma once

#include "entities/enemy.hpp"

namespace entities
{

class Ghost final : public Enemy
{
private:
    static constexpr auto HEALTH = 30;
    static constexpr auto ATTACK_DAMAGE = 7;
    static constexpr auto BLOCK_AMOUNT = 10;
    static constexpr auto VULNERABLE_DURATION = 2;

public:
    Ghost();
};

}
