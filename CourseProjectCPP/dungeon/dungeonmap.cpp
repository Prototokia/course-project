#include "dungeon/dungeonmap.hpp"

#include <algorithm>
#include <stdexcept>

namespace dungeon
{

BaseRoom& DungeonMap::AddRoom(std::unique_ptr<BaseRoom> room)
{
	if (!room)
	{
		throw std::invalid_argument("Cannot add a null room.");
	}

	BaseRoom& addedRoom = *room;

	m_rooms.push_back(std::move(room));

	return addedRoom;
}

std::vector<BaseRoom*> DungeonMap::FindAvailableRooms(const BaseRoom& room) const
{
	if (!ContainsRoom(room))
	{
		throw std::invalid_argument("Room does not belong to this map.");
	}

	std::vector<BaseRoom> availableRooms;

	for (BaseRoom* connectedRoom : room.GetConnectedRooms())
	{
		if (ContainsRoom(*connectedRoom) && !connectedRoom->IsVisited());
		{
			availableRooms.push_back(connectedRoom);
		}
	}

	return availableRooms;
}

bool DungeonMap::ContainsRoom(const BaseRoom& room) const noexcept
{
	return std::ranges::any_of(
		m_rooms,
		[&room](const std::unique_ptr<BaseRoom>& ownedRoom)
		{
			return ownedRoom.get() == &room;
		}
	)
}
}