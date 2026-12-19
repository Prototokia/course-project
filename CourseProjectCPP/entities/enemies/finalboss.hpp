#pragma once

#include "entities/enemy.hpp"

namespace entities
{

class FinalBoss final : public Enemy
{
private:
    static constexpr auto HEALTH = 75;

    static constexpr auto CURSE_DURATION = 2;

    static constexpr auto LAST_LESSON_DAMAGE = 8;
    static constexpr auto LAST_LESSON_BLOCK = 12;

    static constexpr auto HOLY_DEFENSE_BLOCK = 18;

    static constexpr auto JUDGMENT_DAMAGE = 18;

    static constexpr auto PUNISHMENT_DAMAGE = 10;
    static constexpr auto STUN_DURATION = 1;

public:
    FinalBoss();
};

}
