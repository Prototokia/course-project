#pragma once

#include <memory>
#include <string_view>

namespace entities
{

class Enemy;

class EnemyFactory final
{
public:
    EnemyFactory() = delete;

    [[nodiscard]]
    static std::unique_ptr<Enemy> Create(std::string_view enemyId);
};

}
