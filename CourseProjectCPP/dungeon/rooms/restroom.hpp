#pragma once

#include "dungeon/rooms/baseroom.hpp"

namespace dungeon
{

class RestRoom final : public BaseRoom
{
private:
    static constexpr int HEAL_PERCENT = 30;

public:
    void Interact(entities::Player& player) override;
};

}
