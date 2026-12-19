#include "dungeon/rooms/baseroom.hpp"

#include <algorithm>
#include <stdexcept>

namespace dungeon
{

void BaseRoom::ConnectTo(BaseRoom& room)
{
    if (this == &room)
    {
        throw std::invalid_argument("A room cannot be connected to itself.");
    }

    if (std::ranges::find(m_connectedRooms, &room) == m_connectedRooms.end())
    {
        m_connectedRooms.push_back(&room);
    }
}

}