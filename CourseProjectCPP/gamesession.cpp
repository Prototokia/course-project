#include "gamesession.hpp"

#include "cards/cardfactory.hpp"
#include "dungeon/rooms/combatroom.hpp"
#include "dungeon/rooms/eventroom.hpp"
#include "dungeon/rooms/restroom.hpp"
#include "dungeon/rooms/shop/shoproom.hpp"
#include "ui/consoleinput.hpp"

#include <iostream>
#include <stdexcept>
#include <string_view>
#include <utility>

namespace game
{

void GameSession::StartNewGame()
{
    if (m_runState != RunState::eNotStarted)
    {
        throw std::logic_error("Game session has already been started.");
    }

    for (int i = 0; i < STARTING_MANA_RAY_COUNT; i++)
    {
        auto card = cards::CardFactory::Create("mana-ray");
        m_player.AddCardToDeck(std::shared_ptr<cards::BaseCard>{ std::move(card) });
    }

    for (int i = 0; i < STARTING_BARRIER_COUNT; i++)
    {
        auto card = cards::CardFactory::Create("barrier");
        m_player.AddCardToDeck(std::shared_ptr<cards::BaseCard>{ std::move(card) });
    }

    m_dungeonMap = dungeon::DungeonMap::Generate();

    m_currentRoom = m_dungeonMap.GetStartRoom();

    if (!m_currentRoom)
    {
        throw std::logic_error("Dungeon has no starting room.");
    }

    m_runState = RunState::eInProgress;
}

void GameSession::Run()
{
    if (m_runState == RunState::eNotStarted)
    {
        throw std::logic_error("Game session has not been started.");
    }

    if (m_runState != RunState::eInProgress)
    {
        return;
    }

    std::cout << "\nPress Q at any input prompt to quit the game.\n\n";

    try
    {
        while (m_runState == RunState::eInProgress)
        {
            if (!m_currentRoom)
            {
                throw std::logic_error("Current room is null.");
            }

            std::cout << "\n========== CURRENT ROOM ==========\n";

            m_currentRoom->Interact(m_player);

            if (m_player.GetCurrentHealth() <= 0)
            {
                m_runState = RunState::eDefeat;
                break;
            }

            if (m_currentRoom == m_dungeonMap.GetFinalRoom())
            {
                auto* combatRoom = dynamic_cast<dungeon::CombatRoom*>(m_currentRoom);

                if (!combatRoom)
                {
                    throw std::logic_error("Final room is not a CombatRoom.");
                }

                if (combatRoom->IsCleared())
                {
                    m_runState = RunState::eVictory;
                    break;
                }
            }

            const auto availableRooms = m_dungeonMap.FindAvailableRooms(*m_currentRoom);

            if (availableRooms.empty())
            {
                throw std::logic_error("No available rooms to continue the run.");
            }

            std::cout << "\n========== AVAILABLE ROOMS ==========\n";

            for (std::size_t i = 0; i < availableRooms.size(); ++i)
            {
                auto* room = availableRooms[i];

                std::string_view roomName{ "Unknown room" };

                if (room == m_dungeonMap.GetFinalRoom())
                {
                    roomName = "Final Boss";
                }
                else if (dynamic_cast<dungeon::CombatRoom*>(room))
                {
                    roomName = "Combat";
                }
                else if (dynamic_cast<dungeon::EventRoom*>(room))
                {
                    roomName = "Event";
                }
                else if (dynamic_cast<dungeon::ShopRoom*>(room))
                {
                    roomName = "Shop";
                }
                else if (dynamic_cast<dungeon::RestRoom*>(room))
                {
                    roomName = "Rest";
                }

                std::cout << i + 1 << ". " << roomName << '\n';
            }

            std::cout << "\nChoose the next room: ";

            int choice{};

            if (!ui::ConsoleInput::ReadInteger(std::cin, choice))
            {
                std::cout << "Invalid input.\n";
                continue;
            }

            if (choice < 1 || choice > static_cast<int>(availableRooms.size()))
            {
                std::cout << "Invalid room selection.\n";
                continue;
            }

            m_currentRoom = availableRooms[static_cast<std::size_t>(choice - 1)];
        }
    }
    catch (const ui::QuitRequested&)
    {
        m_runState = RunState::eAbandoned;
    }

    std::cout << "\n========== RUN FINISHED ==========\n";

    std::cout << "Player HP: " << m_player.GetCurrentHealth()
        << '/' << m_player.GetMaxHealth() << '\n';

    std::cout << "Coins: " << m_player.GetCoins() << '\n';

    switch (m_runState)
    {
    case RunState::eVictory:
        std::cout << "\nVICTORY! You defeated the Final Boss!\n";
        break;

    case RunState::eDefeat:
        std::cout << "\nDEFEAT! Your adventure has ended.\n";
        break;

    case RunState::eAbandoned:
        std::cout << "\nRUN ABANDONED. You left the adventure.\n";
        break;

    default:
        break;
    }
}

}