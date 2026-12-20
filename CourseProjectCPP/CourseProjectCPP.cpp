// CourseProjectCPP.cpp: определяет точку входа для приложения.

#include "CourseProjectCPP.h"

#include <iostream>
#include <memory>
#include <span>
#include <vector>
#include <cstddef>
#include <utility>

void RunCombatScenario()
{
    entities::Player player{ 100, 3, 0 };

    auto fireStorm = cards::CardFactory::Create("fire-storm");

    player.AddCardToDeck(
        std::shared_ptr<cards::BaseCard>{ std::move(fireStorm) }
    );

    std::vector<std::unique_ptr<entities::Enemy>> enemies;

    enemies.push_back(
        entities::EnemyFactory::Create("slime")
    );

    enemies.push_back(
        entities::EnemyFactory::Create("skeleton")
    );

    combat::CombatController controller{ player, enemies, 1 };

    controller.StartCombat();

    int turn = 1;

    while (!controller.IsCombatFinished())
    {
        std::cout << "\n========== TURN " << turn << " ==========\n";

        std::cout << "Player HP: "
            << player.GetCurrentHealth() << '\n';

        std::cout << "Player mana: "
            << player.GetCurrentMana() << '\n';

        for (const auto& enemy : enemies)
        {
            if (enemy->GetCurrentHealth() <= 0)
            {
                continue;
            }

            std::cout << enemy->GetName()
                << " intent: "
                << enemy->GetCurrentIntent()->GetDescription()
                << '\n';
        }

        std::vector<combat::ITarget*> targets;

        for (const auto& enemy : enemies)
        {
            if (enemy->GetCurrentHealth() > 0)
            {
                targets.push_back(enemy.get());
            }
        }

        if (targets.empty())
        {
            break;
        }

        const bool cardPlayed = player.PlayCard(
            0,
            std::span<combat::ITarget* const>{ targets }
        );

        if (!cardPlayed)
        {
            std::cout << "Failed to play Fire Storm.\n";
            break;
        }

        std::cout << "\nAfter Fire Storm:\n";

        for (const auto& enemy : enemies)
        {
            std::cout << enemy->GetName()
                << " HP: " << enemy->GetCurrentHealth()
                << '\n';
        }

        controller.RunEnemyPhase();

        std::cout << "\nAfter enemy phase:\n";

        std::cout << "Player HP: "
            << player.GetCurrentHealth() << '\n';

        for (const auto& enemy : enemies)
        {
            std::cout << enemy->GetName()
                << " HP: " << enemy->GetCurrentHealth()
                << '\n';
        }

        ++turn;
    }

    std::cout << "\n========== COMBAT FINISHED ==========\n";

    switch (controller.GetCombatState())
    {
    case combat::CombatController::CombatState::ePlayerVictory:
        std::cout << "PLAYER VICTORY!\n";
        break;

    case combat::CombatController::CombatState::ePlayerDefeat:
        std::cout << "PLAYER DEFEAT!\n";
        break;

    default:
        std::cout << "COMBAT NOT FINISHED.\n";
        break;
    }

    // Получение награды после победы.
    if (controller.GetCombatState() ==
        combat::CombatController::CombatState::ePlayerVictory)
    {
        auto reward = combat::BattleReward::Generate(controller);

        if (!reward)
        {
            std::cout << "Failed to generate reward.\n";
        }
        else
        {
            std::cout << "\n========== BATTLE REWARD ==========\n";

            std::cout << "Coins: "
                << reward->GetCoins() << '\n';

            const auto& cardOptions = reward->GetCardOptions();

            for (std::size_t i = 0; i < cardOptions.size(); ++i)
            {
                std::cout << "\n[" << i << "]\n";
                std::cout << *cardOptions[i] << '\n';
            }

            std::cout << "\nChoose a card (0-2): ";

            std::size_t selectedIndex{};

            if (!(std::cin >> selectedIndex))
            {
                std::cout << "Invalid input.\n";
            }
            else
            {
                const int previousCoins = player.GetCoins();

                if (reward->ChooseCard(player, selectedIndex))
                {
                    std::cout << "\nReward claimed!\n";

                    std::cout << "Coins received: "
                        << player.GetCoins() - previousCoins << '\n';

                    std::cout << "Current coins: "
                        << player.GetCoins() << '\n';

                    std::cout << "\nUpdated deck:\n";

                    for (const auto& [cardName, count] :
                        player.GetDeckComposition())
                    {
                        std::cout << cardName << ": " << count << '\n';
                    }

                    // Проверка 1: нельзя получить одну награду дважды.
                    std::cout << "\n========== REPEATED CLAIM CHECK ==========\n";

                    const int coinsAfterFirstClaim = player.GetCoins();

                    const bool secondClaimAccepted =
                        reward->ChooseCard(player, selectedIndex);

                    const bool coinsUnchanged =
                        player.GetCoins() == coinsAfterFirstClaim;

                    std::cout << "Second claim rejected: "
                        << (!secondClaimAccepted ? "yes" : "no")
                        << '\n';

                    std::cout << "Coins unchanged: "
                        << (coinsUnchanged ? "yes" : "no")
                        << '\n';
                }
                else
                {
                    std::cout << "Invalid reward selection.\n";
                }
            }
        }
    }

    std::cout << "\n========== DEFEAT REWARD CHECK ==========\n";

    entities::Player defeatedPlayer{ 100, 3, 0 };

    std::vector<std::unique_ptr<entities::Enemy>> defeatedEnemies;

    combat::CombatController defeatController{
        defeatedPlayer,
        defeatedEnemies,
        1
    };

    defeatController.FinishCombat(
        combat::CombatController::CombatState::ePlayerDefeat
    );

    auto defeatReward = combat::BattleReward::Generate(defeatController);

    std::cout << "Reward generated after defeat: "
        << (defeatReward.has_value() ? "yes" : "no")
        << '\n';
}

int main()
{
    RunCombatScenario();

    return 0;
}