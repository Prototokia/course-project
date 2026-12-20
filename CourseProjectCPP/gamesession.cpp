#include "gamesession.hpp"

#include "cards/cardfactory.hpp"
#include "dungeon/rooms/combatroom.hpp"

#include "ui/consoleinput.hpp"
#include "ui/dungeonview.hpp"
#include "utils/consolecolor.hpp"

#include <iostream>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <string>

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

    ui::DungeonView view;
    std::string statusMessage;

    try
    {
        while (m_runState == RunState::eInProgress)
        {
            if (!m_currentRoom)
            {
                throw std::logic_error("Current room is null.");
            }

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

            view.RenderAvailableRooms(
                m_player,
                availableRooms,
                m_dungeonMap.GetFinalRoom(),
                statusMessage
            );

            statusMessage.clear();

            int choice{};

            if (!ui::ConsoleInput::ReadInteger(std::cin, choice))
            {
                statusMessage = "Invalid input.";
                continue;
            }

            if (choice < 1 || choice > static_cast<int>(availableRooms.size()))
            {
                statusMessage = "Invalid room selection.";
                continue;
            }

            m_currentRoom = availableRooms[static_cast<std::size_t>(choice - 1)];
        }
    }
    catch (const ui::QuitRequested&)
    {
        m_runState = RunState::eAbandoned;
    }

    utils::console::Clear();

    std::cout << utils::console::CYAN
        << "================================ RUN FINISHED ================================\n"
        << utils::console::RESET << '\n';

    std::cout << "Player HP: " << m_player.GetCurrentHealth()
        << '/' << m_player.GetMaxHealth() << '\n';

    std::cout << "Coins: " << m_player.GetCoins() << '\n';

    switch (m_runState)
    {
    case RunState::eVictory:
        std::cout << utils::console::GREEN << utils::console::BOLD
            << "\nVICTORY! You defeated the Final Boss!\n"
            << utils::console::RESET;
        break;

    case RunState::eDefeat:
        std::cout << utils::console::RED << utils::console::BOLD
            << "\nDEFEAT! Your adventure has ended.\n"
            << utils::console::RESET;
        break;

    case RunState::eAbandoned:
        std::cout << utils::console::YELLOW
            << "\nRUN ABANDONED. You left the adventure.\n"
            << utils::console::RESET;
        break;

    default:
        break;
    }
}

}