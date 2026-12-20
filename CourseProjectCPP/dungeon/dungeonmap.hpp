#pragma once

#include "dungeon/rooms/baseroom.hpp"

#include <memory>
#include <vector>
#include <array>
#include <cstddef>
#include <random>
#include <stdexcept>

namespace dungeon
{

class DungeonMap
{
private:
	static constexpr std::size_t PATH_COUNT = 4;
	static constexpr std::size_t INTERMEDIATE_LAYER_COUNT = 6;
	static constexpr std::size_t LAYER_WIDTH = 3;

	static constexpr int MAX_EVENT_ROOMS = 4;
	static constexpr int MAX_SHOP_ROOMS = 3;

	using Path = std::array<std::size_t, INTERMEDIATE_LAYER_COUNT>;

	using Paths = std::vector<Path>;

	using RoomLayer = std::array<BaseRoom*, LAYER_WIDTH>;

	using RoomLayers = std::array<RoomLayer, INTERMEDIATE_LAYER_COUNT>;

	std::vector<std::unique_ptr<BaseRoom>> m_rooms;

	BaseRoom* m_startRoom{ nullptr };
	BaseRoom* m_finalRoom{ nullptr };

	[[nodiscard]]
	Paths GeneratePaths(std::mt19937& generator) const;

	[[nodiscard]]
	RoomLayers CreateIntermediateRooms(const Paths& paths, std::mt19937& generator);

	[[nodiscard]]
	std::unique_ptr<BaseRoom> CreateRandomRoom(int& eventRoomCount, int& shopRoomCount, std::mt19937& generator) const;

	void ConnectPaths(const Paths& paths, const RoomLayers& layers, BaseRoom& startRoom, BaseRoom& preBossRoom) const;

	bool ContainsRoom(const BaseRoom& room) const noexcept;

public:
	DungeonMap() = default;

	DungeonMap(const DungeonMap&) = delete;
	DungeonMap& operator=(const DungeonMap&) = delete;

	DungeonMap(DungeonMap&&) noexcept = default;
	DungeonMap& operator=(DungeonMap&&) noexcept = default;

	BaseRoom& AddRoom(std::unique_ptr<BaseRoom> room);

	std::vector<BaseRoom*> FindAvailableRooms(const BaseRoom& room) const;

	[[nodiscard]]
	static DungeonMap Generate();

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