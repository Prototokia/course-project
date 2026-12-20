#pragma once

#include "dungeon/rooms/baseroom.hpp"
#include "entities/enemy.hpp"

#include <memory>
#include <vector>

namespace dungeon
{

class CombatRoom final : public BaseRoom
{
private:
    std::vector<std::unique_ptr<entities::Enemy>> m_enemies;

public:
    explicit CombatRoom(std::vector<std::unique_ptr<entities::Enemy>> enemies);

    void Interact(entities::Player& player) override;

    [[nodiscard]]
    bool IsCleared() const noexcept;
};

}