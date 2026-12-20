#pragma once

#include "dungeon/rooms/baseroom.hpp"
#include "entities/player.hpp"

#include <string_view>
#include <vector>

namespace ui
{

class DungeonView final
{
private:
    static constexpr int PANEL_WIDTH = 37;
    static constexpr int PANEL_CONTENT_WIDTH = PANEL_WIDTH - 4;

public:
    void RenderAvailableRooms(const entities::Player& player, const std::vector<dungeon::BaseRoom*>& availableRooms, const dungeon::BaseRoom* finalRoom, std::string_view statusMessage = {}) const;
};

}
