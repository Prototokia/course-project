#pragma once

#include "dungeon/rooms/baseroom.hpp"

#include <memory>
#include <vector>

namespace dungeon
{

class DungeonMap
{
private:
	std::vector<std::unique_ptr<BaseRoom>> m_rooms;

	BaseRoom* m_startRoom{ nullptr };
	BaseRoom* m_finalRoom{ nullptr };

	bool ContainsRoom(const BaseRoom& room) const noexcept;

public:
	BaseRoom& AddRoom(std::unique_ptr<BaseRoom> room);

	std::vector<BaseRoom*> FindAvailableRooms(const BaseRoom& room) const;

	BaseRoom* GetStartRoom() const noexcept
	{
		return m_startRoom;
	}
	BaseRoom* GetFinalRoom() const noexcept 
	{
		return m_finalRoom;
	}

	void SetStartRoom(BaseRoom& room)
	{
		if (!ContainsRoom(room))
		{
			throw std::invalid_argument("Start room does not belong to this map.");
		}

		m_startRoom = &room;
	}
	void SetFinalRoom(BaseRoom& room)
	{
		if (!ContainsRoom(room))
		{
			throw std::invalid_argument("Final room does not belong to this map.");
		}

		m_finalRoom = &room;
	}
};
}