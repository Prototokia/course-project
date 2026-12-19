// CourseProjectCPP.cpp: определяет точку входа для приложения.
//
#include "CourseProjectCPP.h"

int main()
{
    entities::Player player{ 30, 3, 0 };

    player.AddCardToDeck(std::make_shared<cards::ManaRayCard>());

    std::vector<std::unique_ptr<entities::Enemy>> enemies;

    auto enemy = std::make_unique<entities::Enemy>("Training Dummy", 14);

    auto combination = std::make_unique<combat::CompositeIntent>();

    combination->AddIntent(
        std::make_unique<combat::AttackIntent>(3));

    combination->AddIntent(
        std::make_unique<combat::BlockIntent>(2));

    enemy->AddIntent(std::move(combination));

    enemies.push_back(std::move(enemy));

    combat::CombatController controller{
        player,
        enemies,
        1
    };

    controller.StartCombat();

    std::cout << "Combat started!\n";

    int round = 1;

    while (!controller.IsCombatFinished())
    {
        std::cout << "\n===== ROUND " << round << " =====\n";

        if (controller.GetCombatState() ==
            combat::CombatController::CombatState::ePlayerTurn)
        {
            std::cout << "Player turn\n";

            // Игрок разыгрывает карту.
            const bool played = player.PlayCard(0, *enemies.front());

            if (played)
            {
                std::cout << "Enemy health: "
                    << enemies.front()->GetCurrentHealth()
                    << '\n';
            }

            player.EndTurn();

            controller.RunEnemyPhase();

            std::cout << "Player health: "
                << player.GetCurrentHealth()
                << '\n';
        }

        ++round;
    }

    if (controller.GetCombatState() ==
        combat::CombatController::CombatState::ePlayerVictory)
    {
        std::cout << "\nPLAYER VICTORY!\n";
    }
    else if (controller.GetCombatState() ==
        combat::CombatController::CombatState::ePlayerDefeat)
    {
        std::cout << "\nPLAYER DEFEAT!\n";
    }

    return 0;
}
