// CourseProjectCPP.cpp: определяет точку входа для приложения.
//
#include "CourseProjectCPP.h"

void RunCombatScenario()
{
    // Create player
    entities::Player player{ 100, 3, 0 };

    // Add Fire Storm to the deck
    auto fireStorm = cards::CardFactory::Create("fire-storm");

    player.AddCardToDeck(
        std::shared_ptr<cards::BaseCard>{ std::move(fireStorm) }
    );

    // Create enemies
    std::vector<std::unique_ptr<entities::Enemy>> enemies;

    enemies.push_back(
        entities::EnemyFactory::Create("slime")
    );

    enemies.push_back(
        entities::EnemyFactory::Create("skeleton")
    );

    // Create combat controller
    combat::CombatController controller{ player, enemies, 1 };

    controller.StartCombat();

    int turn = 1;

    while (!controller.IsCombatFinished())
    {
        std::cout << "\n========== TURN " << turn << " ==========\n";

        std::cout << "Player HP: " << player.GetCurrentHealth() << '\n';
        std::cout << "Player mana: " << player.GetCurrentMana() << '\n';

        // Show enemy intents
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

        // Collect all alive enemies as targets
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

        // Play Fire Storm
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

        // Run enemy phase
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
}

int main()
{
    return 0;
}
