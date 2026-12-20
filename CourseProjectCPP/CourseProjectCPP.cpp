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
    auto map = dungeon::DungeonMap::Generate();

    auto* startRoom = map.GetStartRoom();
    auto* finalRoom = map.GetFinalRoom();

    if (!startRoom || !finalRoom)
    {
        std::cout << "Invalid dungeon map.\n";
        return 1;
    }

    std::vector<dungeon::BaseRoom*> pending{ startRoom };
    std::unordered_set<dungeon::BaseRoom*> visited;

    int combatCount = 0;
    int eventCount = 0;
    int shopCount = 0;
    int restCount = 0;

    while (!pending.empty())
    {
        auto* room = pending.back();
        pending.pop_back();

        if (!visited.insert(room).second)
        {
            continue;
        }

        if (dynamic_cast<dungeon::CombatRoom*>(room))
        {
            ++combatCount;
        }
        else if (dynamic_cast<dungeon::EventRoom*>(room))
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

        for (auto* nextRoom : room->GetConnectedRooms())
        {
            pending.push_back(nextRoom);
        }
    }

    std::cout << "========== DUNGEON MAP ==========\n";
    std::cout << "Total rooms: " << visited.size() << '\n';
    std::cout << "Combat rooms: " << combatCount << '\n';
    std::cout << "Event rooms: " << eventCount << '\n';
    std::cout << "Shop rooms: " << shopCount << '\n';
    std::cout << "Rest rooms: " << restCount << '\n';

    std::cout << "\nStart room reachable: " << (visited.contains(startRoom) ? "yes" : "no") << '\n';

    std::cout << "Final room reachable: " << (visited.contains(finalRoom) ? "yes" : "no") << '\n';

    std::cout << "Shop limit: " << (shopCount <= 3 ? "passed" : "FAILED") << '\n';

    std::cout << "Event limit: " << (eventCount <= 4 ? "passed" : "FAILED") << '\n';

    return 0;
}