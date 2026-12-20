#include "dungeon/rooms/combatroom.hpp"

#include "combat/combatcontroller.hpp"
#include "combat/battlereward.hpp"
#include "combat/iintent.hpp"
#include "ui/consoleinput.hpp"
#include "ui/combatview.hpp"

#include <iostream>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace dungeon
{

CombatRoom::CombatRoom(std::vector<std::unique_ptr<entities::Enemy>> enemies)
    : m_enemies{ std::move(enemies) }
{
    if (m_enemies.empty())
    {
        throw std::invalid_argument("Combat room must contain at least one enemy.");
    }

    for (const auto& enemy : m_enemies)
    {
        if (!enemy)
        {
            throw std::invalid_argument("Combat room cannot contain null enemies.");
        }
    }
}

void CombatRoom::Interact(entities::Player& player)
{
    if (IsVisited())
    {
        std::cout << "This combat room has already been completed.\n";
        return;
    }

    MarkVisited();

    combat::CombatController controller{ player, m_enemies };
    ui::CombatView view;

    controller.StartCombat();

    int turn = 1;
    std::string statusMessage;

    while (!controller.IsCombatFinished())
    {
        if (!controller.CanPlayerAct())
        {
            statusMessage = "Player cannot act this turn.";

            view.RenderCombatScreen(player, m_enemies, turn, false, statusMessage);
            statusMessage.clear();

            controller.RunEnemyPhase();
            ++turn;
            continue;
        }

        view.RenderCombatScreen(player, m_enemies, turn, true, statusMessage);
        statusMessage.clear();

        std::cout << "Choose a card: ";

        int cardChoice{};

        if (!ui::ConsoleInput::ReadInteger(std::cin, cardChoice))
        {
            if (std::cin.eof())
            {
                return;
            }

            statusMessage = "Invalid input.";
            continue;
        }

        if (cardChoice == 0)
        {
            controller.RunEnemyPhase();
            ++turn;
            continue;
        }

        const int handSize = player.GetHandCardCount();

        if (cardChoice < 1 || cardChoice > handSize)
        {
            statusMessage = "Invalid card selection.";
            continue;
        }

        const int cardIndex = cardChoice - 1;
        const auto card = player.GetHandCardAt(cardIndex);

        if (!card)
        {
            statusMessage = "Selected card is unavailable.";
            continue;
        }

        std::optional<std::size_t> targetIndex;

        if (card->RequiresTargetSelection())
        {
            view.RenderTargetSelection(m_enemies);

            std::cout << "Choose target: ";

            int targetChoice{};

            if (!ui::ConsoleInput::ReadInteger(std::cin, targetChoice))
            {
                if (std::cin.eof())
                {
                    return;
                }

                statusMessage = "Invalid input.";
                continue;
            }

            if (targetChoice == 0)
            {
                statusMessage = "Target selection cancelled.";
                continue;
            }

            if (targetChoice < 1 ||
                static_cast<std::size_t>(targetChoice) > m_enemies.size())
            {
                statusMessage = "Invalid target.";
                continue;
            }

            const std::size_t selectedTarget =
                static_cast<std::size_t>(targetChoice - 1);

            if (m_enemies[selectedTarget]->GetCurrentHealth() <= 0)
            {
                statusMessage = "This enemy has already been defeated.";
                continue;
            }

            targetIndex = selectedTarget;
        }

        if (controller.TryPlayCard(cardIndex, targetIndex))
        {
            statusMessage = "Card played successfully.";
        }
        else
        {
            statusMessage = "Failed to play card.";
        }
    }

    view.RenderCombatResult(controller.GetCombatState());

    switch (controller.GetCombatState())
    {
    case combat::CombatController::CombatState::ePlayerVictory:
    {
        auto reward = combat::BattleReward::Generate(controller);

        if (!reward)
        {
            std::cout << "Failed to generate battle reward.\n";
            return;
        }

        view.RenderRewards(*reward);

        const auto& cardOptions = reward->GetCardOptions();

        while (true)
        {
            std::cout << "Choose a card (1-" << cardOptions.size() << "): ";

            int selectedIndex{};

            if (!ui::ConsoleInput::ReadInteger(std::cin, selectedIndex))
            {
                if (std::cin.eof())
                {
                    return;
                }

                std::cout << "Invalid input.\n";
                continue;
            }

            if (selectedIndex < 1 ||
                selectedIndex > static_cast<int>(cardOptions.size()))
            {
                std::cout << "Invalid card selection.\n";
                continue;
            }

            if (reward->ChooseCard(
                player,
                static_cast<std::size_t>(selectedIndex - 1)))
            {
                std::cout << "\nReward claimed!\n";
                std::cout << "Current coins: " << player.GetCoins() << '\n';
                std::cout << "\nUpdated deck:\n";

                for (const auto& [cardName, count] : player.GetDeckComposition())
                {
                    std::cout << cardName << ": " << count << '\n';
                }

                break;
            }

            std::cout << "Failed to claim reward.\n";
        }

        break;
    }

    case combat::CombatController::CombatState::ePlayerDefeat:
        std::cout << "No reward received.\n";
        break;

    default:
        break;
    }
}

bool CombatRoom::IsCleared() const noexcept
{
    if (m_enemies.empty())
    {
        return false;
    }

    for (const auto& enemy : m_enemies)
    {
        if (!enemy || enemy->GetCurrentHealth() > 0)
        {
            return false;
        }
    }

    return true;
}

}