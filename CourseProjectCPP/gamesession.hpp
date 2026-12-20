#pragma once

#include "entities/player.hpp"
#include "dungeon/dungeonmap.hpp"

namespace game
{

class GameSession final
{
private:
    static constexpr int STARTING_HEALTH = 100;
    static constexpr int STARTING_MANA = 3;
    static constexpr int STARTING_COINS = 0;

    static constexpr int STARTING_MANA_RAY_COUNT = 5;
    static constexpr int STARTING_BARRIER_COUNT = 5;

    entities::Player m_player{ STARTING_HEALTH, STARTING_MANA, STARTING_COINS };

    dungeon::DungeonMap m_dungeonMap;

    dungeon::BaseRoom* m_currentRoom{ nullptr };

public:
    enum class RunState
    {
        eNotStarted,
        eInProgress,
        eVictory,
        eDefeat,
        eAbandoned
    };

private:
    RunState m_runState{ RunState::eNotStarted };

public:
    GameSession() = default;

    GameSession(const GameSession&) = delete;
    GameSession& operator=(const GameSession&) = delete;

    GameSession(GameSession&&) = delete;
    GameSession& operator=(GameSession&&) = delete;

    void StartNewGame();
    void Run();

    [[nodiscard]]
    RunState GetRunState() const noexcept
    {
        return m_runState;
    }
};

}
