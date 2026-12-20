#include "dungeon/dungeonmap.hpp"
#include "dungeon/rooms/combatroom.hpp"
#include "dungeon/rooms/eventroom.hpp"
#include "dungeon/rooms/restroom.hpp"
#include "dungeon/rooms/shop/shoproom.hpp"
#include "entities/enemies/enemyfactory.hpp"

#include <array>
#include <random>
#include <string_view>
#include <algorithm>
#include <stdexcept>

namespace dungeon
{

DungeonMap::Paths DungeonMap::GeneratePaths(std::mt19937& generator) const
{
    Paths paths;
    paths.reserve(PATH_COUNT);

    std::uniform_int_distribution<std::size_t> firstPositionDistribution{ 0, LAYER_WIDTH - 1 };

    while (paths.size() < PATH_COUNT)
    {
        Path path{};

        path[0] = firstPositionDistribution(generator);

        for (std::size_t layer = 1; layer < INTERMEDIATE_LAYER_COUNT; layer++)
        {
            const int previousPosition = static_cast<int>(path[layer - 1]);

            const int minPosition = std::max(0, previousPosition - 1);

            const int maxPosition = std::min(static_cast<int>(LAYER_WIDTH) - 1, previousPosition + 1);

            std::uniform_int_distribution<int> nextPositionDistribution{ minPosition, maxPosition };

            path[layer] = static_cast<std::size_t>(nextPositionDistribution(generator));
        }

        if (std::ranges::find(paths, path) == paths.end())
        {
            paths.push_back(path);
        }
    }

    return paths;
}

std::unique_ptr<BaseRoom> DungeonMap::CreateRandomRoom(int& eventRoomCount, int& shopRoomCount, std::mt19937& generator) const
{
    const std::array<double, 4> weights{ 
        50.0, 
        25.0, 
        eventRoomCount < MAX_EVENT_ROOMS ? 15.0 : 0.0, 
        shopRoomCount < MAX_SHOP_ROOMS ? 10.0 : 0.0 
    };

    std::discrete_distribution<int> distribution(weights.begin(), weights.end());

    switch (distribution(generator))
    {
    case 0:
    {
        static constexpr std::array<std::string_view, 5> ENEMY_IDS{ "slime", "skeleton", "witch", "ghost", "animated-armor" };

        auto shuffledIds = ENEMY_IDS;
        std::shuffle(shuffledIds.begin(), shuffledIds.end(), generator);

        std::uniform_int_distribution<int> countDistribution{ 1, 2 };
        const int enemyCount = countDistribution(generator);

        std::vector<std::unique_ptr<entities::Enemy>> enemies;

        for (int i = 0; i < enemyCount; i++)
        {
            enemies.push_back(entities::EnemyFactory::Create(shuffledIds[i]));
        }

        return std::make_unique<CombatRoom>(std::move(enemies));
    }

    case 1:
        return std::make_unique<RestRoom>();

    case 2:
        ++eventRoomCount;
        return std::make_unique<EventRoom>();

    case 3:
        ++shopRoomCount;
        return std::make_unique<ShopRoom>();

    default:
        throw std::logic_error("Invalid room type.");
    }
}

void DungeonMap::ConnectPaths(const Paths& paths, const RoomLayers& layers, BaseRoom& startRoom, BaseRoom& preBossRoom) const
{
    for (const Path& path : paths)
    {
        BaseRoom* previousRoom = &startRoom;

        for (std::size_t layer = 0; layer < INTERMEDIATE_LAYER_COUNT; layer++)
        {
            BaseRoom* currentRoom = layers[layer][path[layer]];

            if (!currentRoom)
            {
                throw std::logic_error("Path contains an invalid room.");
            }

            previousRoom->ConnectTo(*currentRoom);
            previousRoom = currentRoom;
        }

        previousRoom->ConnectTo(preBossRoom);
    }
}

DungeonMap::RoomLayers DungeonMap::CreateIntermediateRooms(const Paths& paths, std::mt19937& generator)
{
    std::array<std::array<bool, LAYER_WIDTH>, INTERMEDIATE_LAYER_COUNT> usedPositions{};

    for (const Path& path : paths)
    {
        for (std::size_t layer = 0; layer < INTERMEDIATE_LAYER_COUNT; layer++)
        {
            usedPositions[layer][path[layer]] = true;
        }
    }

    RoomLayers layers{};

    int eventRoomCount = 0;
    int shopRoomCount = 0;

    for (std::size_t layer = 0; layer < INTERMEDIATE_LAYER_COUNT; layer++)
    {
        for (std::size_t position = 0; position < LAYER_WIDTH; position++)
        {
            if (!usedPositions[layer][position])
            {
                continue;
            }

            layers[layer][position] = &AddRoom(CreateRandomRoom(eventRoomCount, shopRoomCount, generator));
        }
    }

    return layers;
}

DungeonMap DungeonMap::Generate()
{
    std::mt19937 generator{ std::random_device{}() };

    DungeonMap map;

    const Paths paths = map.GeneratePaths(generator);

    static constexpr std::array<std::string_view, 5> ENEMY_IDS{"slime", "skeleton", "witch", "ghost", "animated-armor"};

    auto shuffledIds = ENEMY_IDS;
    std::shuffle(shuffledIds.begin(), shuffledIds.end(), generator);

    std::uniform_int_distribution<int> countDistribution{ 1, 2 };
    const int enemyCount = countDistribution(generator);

    std::vector<std::unique_ptr<entities::Enemy>> enemies;

    for (int i = 0; i < enemyCount; ++i)
    {
        enemies.push_back(entities::EnemyFactory::Create(shuffledIds[i]));
    }

    auto& startRoom = map.AddRoom(std::make_unique<CombatRoom>(std::move(enemies)));

    map.SetStartRoom(startRoom);

    const RoomLayers layers = map.CreateIntermediateRooms(paths, generator);

    auto& preBossRoom = map.AddRoom(std::make_unique<RestRoom>());

    std::vector<std::unique_ptr<entities::Enemy>> bossEnemies;
    bossEnemies.push_back(entities::EnemyFactory::Create("final-boss"));

    auto& finalRoom = map.AddRoom(std::make_unique<CombatRoom>(std::move(bossEnemies)));

    map.SetFinalRoom(finalRoom);

    map.ConnectPaths(paths, layers, startRoom, preBossRoom);
    preBossRoom.ConnectTo(finalRoom);

    return map;
}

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

    std::vector<BaseRoom*> availableRooms;

    for (BaseRoom* connectedRoom : room.GetConnectedRooms())
    {
        if (connectedRoom && ContainsRoom(*connectedRoom) && !connectedRoom->IsVisited())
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
    );
}
}