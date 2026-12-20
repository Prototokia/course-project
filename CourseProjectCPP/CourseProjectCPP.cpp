// CourseProjectCPP.cpp: определяет точку входа для приложения.

#include "CourseProjectCPP.h"

#include <iostream>
#include <memory>
#include <span>
#include <vector>
#include <cstddef>
#include <utility>
#include <unordered_set>

int main()
{
    constexpr int GENERATION_COUNT = 10000;

    for (int attempt = 0; attempt < GENERATION_COUNT; ++attempt)
    {
        auto map = dungeon::DungeonMap::Generate();

        auto* startRoom = map.GetStartRoom();
        auto* finalRoom = map.GetFinalRoom();

        const auto fail = [attempt](const char* message)
            {
                std::cerr << "Generation " << attempt + 1
                    << " failed: " << message << '\n';
                return 1;
            };

        if (!startRoom || !finalRoom)
        {
            return fail("Start or final room is null.");
        }

        if (!dynamic_cast<dungeon::CombatRoom*>(startRoom))
        {
            return fail("Start room is not CombatRoom.");
        }

        if (!dynamic_cast<dungeon::CombatRoom*>(finalRoom))
        {
            return fail("Final room is not CombatRoom.");
        }

        if (!finalRoom->GetConnectedRooms().empty())
        {
            return fail("Final room has outgoing connections.");
        }

        std::vector<dungeon::BaseRoom*> rooms;
        std::vector<dungeon::BaseRoom*> pending{ startRoom };
        std::unordered_set<dungeon::BaseRoom*> discovered;

        while (!pending.empty())
        {
            auto* room = pending.back();
            pending.pop_back();

            if (!discovered.insert(room).second)
            {
                continue;
            }

            rooms.push_back(room);

            for (auto* nextRoom : room->GetConnectedRooms())
            {
                if (!nextRoom)
                {
                    return fail("Null room connection.");
                }

                pending.push_back(nextRoom);
            }
        }

        std::unordered_map<dungeon::BaseRoom*, int> inDegree;

        for (auto* room : rooms)
        {
            inDegree[room] = 0;
        }

        for (auto* room : rooms)
        {
            for (auto* nextRoom : room->GetConnectedRooms())
            {
                ++inDegree[nextRoom];
            }
        }

        int rootCount = 0;

        for (auto* room : rooms)
        {
            if (inDegree[room] == 0)
            {
                ++rootCount;

                if (room != startRoom)
                {
                    return fail("Unexpected root room.");
                }
            }
        }

        if (rootCount != 1)
        {
            return fail("Invalid number of root rooms.");
        }

        std::vector<dungeon::BaseRoom*> ready;

        for (auto* room : rooms)
        {
            if (inDegree[room] == 0)
            {
                ready.push_back(room);
            }
        }

        std::vector<dungeon::BaseRoom*> topologicalOrder;

        while (!ready.empty())
        {
            auto* room = ready.back();
            ready.pop_back();

            topologicalOrder.push_back(room);

            for (auto* nextRoom : room->GetConnectedRooms())
            {
                --inDegree[nextRoom];

                if (inDegree[nextRoom] == 0)
                {
                    ready.push_back(nextRoom);
                }
            }
        }

        if (topologicalOrder.size() != rooms.size())
        {
            return fail("Cycle detected.");
        }

        std::unordered_map<dungeon::BaseRoom*, int> depths;

        for (auto* room : rooms)
        {
            depths[room] = -1;
        }

        depths[startRoom] = 0;

        for (auto* room : topologicalOrder)
        {
            for (auto* nextRoom : room->GetConnectedRooms())
            {
                const int nextDepth = depths[room] + 1;

                if (depths[nextRoom] == -1)
                {
                    depths[nextRoom] = nextDepth;
                }
                else if (depths[nextRoom] != nextDepth)
                {
                    return fail("Room belongs to inconsistent layers.");
                }
            }
        }

        std::array<int, 9> layerCounts{};

        for (auto* room : rooms)
        {
            const int depth = depths[room];

            if (depth < 0 || depth >= static_cast<int>(layerCounts.size()))
            {
                return fail("Invalid room layer.");
            }

            ++layerCounts[depth];
        }

        if (layerCounts[0] != 1 || layerCounts[7] != 1 || layerCounts[8] != 1)
        {
            return fail("Invalid start, pre-boss or final layer.");
        }

        for (int layer = 1; layer <= 6; ++layer)
        {
            if (layerCounts[layer] < 1 || layerCounts[layer] > 3)
            {
                return fail("Invalid intermediate layer width.");
            }
        }

        if (depths[finalRoom] != 8)
        {
            return fail("Final room is not on the last layer.");
        }

        int eventCount = 0;
        int shopCount = 0;
        int restCount = 0;

        for (auto* room : rooms)
        {
            if (dynamic_cast<dungeon::EventRoom*>(room))
            {
                ++eventCount;
            }
            else if (dynamic_cast<dungeon::ShopRoom*>(room))
            {
                ++shopCount;
            }
            else if (dynamic_cast<dungeon::RestRoom*>(room))
            {
                ++restCount;
            }
        }

        if (eventCount > 4)
        {
            return fail("Event room limit exceeded.");
        }

        if (shopCount > 3)
        {
            return fail("Shop room limit exceeded.");
        }

        dungeon::BaseRoom* preBossRoom = nullptr;
        int finalIncomingCount = 0;

        for (auto* room : rooms)
        {
            for (auto* nextRoom : room->GetConnectedRooms())
            {
                if (nextRoom == finalRoom)
                {
                    preBossRoom = room;
                    ++finalIncomingCount;
                }
            }
        }

        if (finalIncomingCount != 1
            || !dynamic_cast<dungeon::RestRoom*>(preBossRoom))
        {
            return fail("Final room is not preceded by a single RestRoom.");
        }

        if (depths[preBossRoom] != 7)
        {
            return fail("Pre-boss rest room is on an invalid layer.");
        }

        std::unordered_map<dungeon::BaseRoom*, bool> reachesFinal;

        for (auto* room : rooms)
        {
            reachesFinal[room] = false;
        }

        reachesFinal[finalRoom] = true;

        for (auto it = topologicalOrder.rbegin(); it != topologicalOrder.rend(); ++it)
        {
            auto* room = *it;

            for (auto* nextRoom : room->GetConnectedRooms())
            {
                if (reachesFinal[nextRoom])
                {
                    reachesFinal[room] = true;
                    break;
                }
            }
        }

        for (auto* room : rooms)
        {
            if (!reachesFinal[room])
            {
                return fail("A room has no path to the final boss.");
            }
        }
    }

    std::cout << "\n100 dungeon generations passed successfully!\n";

    return 0;
}