#include "dungeon/rooms/combatroom.hpp"

#include "combat/combatcontroller.hpp"
#include "combat/battlereward.hpp"
#include "combat/iintent.hpp"
#include "utils/readinteger.hpp"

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

    controller.StartCombat();

    int turn = 1;

    while (!controller.IsCombatFinished())
    {
        std::cout << "\n========== TURN " << turn << " ==========\n";

        std::cout << "\nPlayer HP: " << player.GetCurrentHealth() << '/' << player.GetMaxHealth() << '\n';

        std::cout << "Player mana: " << player.GetCurrentMana() << '/' << player.GetMaxMana() << '\n';

        std::cout << "Player block: " << player.GetBlock() << '\n';

        std::cout << "\n========== ENEMIES ==========\n";

        for (const auto& enemy : m_enemies)
        {
            std::cout << '\n' << enemy->GetName()
                << " HP: " << enemy->GetCurrentHealth()
                << '/' << enemy->GetMaxHealth()
                << " | Block: " << enemy->GetBlock()
                << '\n';

            if (enemy->GetCurrentHealth() <= 0)
            {
                std::cout << "Defeated\n";
                continue;
            }

            const auto* intent = enemy->GetCurrentIntent();

            if (intent)
            {
                std::cout << "Intent: " << intent->GetDescription() << '\n';
            }
        }

        if (!controller.CanPlayerAct())
        {
            std::cout << "\nPlayer cannot act this turn.\n";

            controller.RunEnemyPhase();

            ++turn;
            continue;
        }

        std::cout << "\n========== PLAYER HAND ==========\n";

        for (int i = 0; i < player.GetHandCardCount(); ++i)
        {
            const auto card = player.GetHandCardAt(i);

            if (!card)
            {
                continue;
            }

            std::cout << "\n[" << i + 1 << "]\n";
            std::cout << *card << '\n';
        }

        std::cout << "\n[0] End turn\n";
        std::cout << "Choose a card: ";

        int cardChoice{};

        if (!utils::ReadInteger(std::cin, cardChoice))
        {
            if (std::cin.eof())
            {
                return;
            }

            std::cout << "Invalid input.\n";
            continue;
        }

        if (cardChoice == 0)
        {
            controller.RunEnemyPhase();

            ++turn;
            continue;
        }

        if (cardChoice < 1 || cardChoice > player.GetHandCardCount())
        {
            std::cout << "Invalid card selection.\n";
            continue;
        }

        const int cardIndex = cardChoice - 1;

        std::cout << "\n========== SELECT TARGET ==========\n";

        for (std::size_t i = 0; i < m_enemies.size(); ++i)
        {
            const auto& enemy = m_enemies[i];

            if (enemy->GetCurrentHealth() <= 0)
            {
                continue;
            }

            std::cout << i + 1 << ". " << enemy->GetName() << " (HP: " << enemy->GetCurrentHealth() << ")\n";
        }

        std::cout << "0. All living enemies\n";
        std::cout << "Choose target: ";

        int targetChoice{};

        if (!utils::ReadInteger(std::cin, targetChoice))
        {
            if (std::cin.eof())
            {
                return;
            }

            std::cout << "Invalid input.\n";
            continue;
        }

        if (targetChoice < 0 || static_cast<std::size_t>(targetChoice) > m_enemies.size())
        {
            std::cout << "Invalid target.\n";
            continue;
        }

        std::optional<std::size_t> targetIndex;

        if (targetChoice > 0)
        {
            targetIndex = static_cast<std::size_t>(targetChoice - 1);
        }

        if (!controller.TryPlayCard(cardIndex, targetIndex))
        {
            std::cout << "Failed to play card.\n";
        }
    }

    std::cout << "\n========== COMBAT FINISHED ==========\n";

    switch (controller.GetCombatState())
    {
    case combat::CombatController::CombatState::ePlayerVictory:
    {
        std::cout << "PLAYER VICTORY!\n";

        auto reward = combat::BattleReward::Generate(controller);

        if (!reward)
        {
            std::cout << "Failed to generate battle reward.\n";
            return;
        }

        std::cout << "\n========== BATTLE REWARD ==========\n";

        std::cout << "Coins: " << reward->GetCoins() << '\n';

        const auto& cardOptions = reward->GetCardOptions();

        for (std::size_t i = 0; i < cardOptions.size(); ++i)
        {
            std::cout << "\n[" << i + 1 << "]\n";
            std::cout << *cardOptions[i] << '\n';
        }

        while (true)
        {
            std::cout << "\nChoose a card (1-"
                << cardOptions.size() << "): ";

            int selectedIndex{};

            if (!utils::ReadInteger(std::cin, selectedIndex))
            {
                if (std::cin.eof())
                {
                    return;
                }

                std::cout << "Invalid input.\n";
                continue;
            }

            if (selectedIndex < 1
                || selectedIndex > static_cast<int>(cardOptions.size()))
            {
                std::cout << "Invalid card selection.\n";
                continue;
            }

            if (reward->ChooseCard(
                player,
                static_cast<std::size_t>(selectedIndex - 1)))
            {
                std::cout << "\nReward claimed!\n";

                std::cout << "Current coins: "
                    << player.GetCoins() << '\n';

                std::cout << "\nUpdated deck:\n";

                for (const auto& [cardName, count] :
                    player.GetDeckComposition())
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

        std::cout << "PLAYER DEFEAT!\n";
        std::cout << "No reward received.\n";

        break;

    default:

        std::cout << "COMBAT NOT FINISHED.\n";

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