#pragma once

#include "entities/enemy.hpp"

namespace entities
{

class Slime final : public Enemy
{
private:
    static constexpr auto HEALTH = 30;
    static constexpr auto ATTACK_DAMAGE = 6;
    static constexpr auto WEAKNESS_DURATION = 1;

public:
    Slime();
};

}
