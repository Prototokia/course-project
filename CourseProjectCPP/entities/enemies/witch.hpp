#pragma once

#include "entities/enemy.hpp"

namespace entities
{

class Witch final : public Enemy
{
private:
    static constexpr auto HEALTH = 32;
    static constexpr auto ATTACK_DAMAGE = 8;
    static constexpr auto BLOCK_AMOUNT = 15;

    static constexpr auto CURSE_DURATION = 1;

public:
    Witch();
};

}
