#pragma once

#include "dungeon/rooms/baseroom.hpp"

namespace dungeon
{

class EventRoom final : public BaseRoom
{
public:
    void Interact(entities::Player& player) override;
};

}