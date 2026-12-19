#include "enemyfactory.hpp"

#include "slime.hpp"
#include "skeleton.hpp"
#include "witch.hpp"
#include "ghost.hpp"
#include "animatedarmor.hpp"
#include "finalboss.hpp"

#include <stdexcept>
#include <unordered_map>

namespace entities
{

std::unique_ptr<Enemy> EnemyFactory::Create(std::string_view enemyId)
{
    using Creator = std::unique_ptr<Enemy>(*)();

    static const std::unordered_map<std::string_view, Creator> creators{
        { "slime", []() -> std::unique_ptr<Enemy> { return std::make_unique<Slime>(); } },
        { "skeleton", []() -> std::unique_ptr<Enemy> { return std::make_unique<Skeleton>(); } },
        { "witch", []() -> std::unique_ptr<Enemy> { return std::make_unique<Witch>(); } },
        { "ghost", []() -> std::unique_ptr<Enemy> { return std::make_unique<Ghost>(); } },
        { "animated-armor", []() -> std::unique_ptr<Enemy> { return std::make_unique<AnimatedArmor>(); } },
        { "final-boss", []() -> std::unique_ptr<Enemy> { return std::make_unique<FinalBoss>(); } }
    };

    const auto it = creators.find(enemyId);

    if (it == creators.end())
    {
        throw std::invalid_argument("Unknown enemy ID.");
    }

    return it->second();
}

}