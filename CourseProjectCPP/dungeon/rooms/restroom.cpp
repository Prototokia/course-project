#include "dungeon/rooms/restroom.hpp"

#include "ui/consoleinput.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

namespace dungeon
{

void RestRoom::Interact(entities::Player& player)
{
    if (IsVisited())
    {
        std::cout << "You have already used this resting place.\n";
        return;
    }

    MarkVisited();

    std::vector<int> upgradeableCardIndices;

    for (int i = 0; i < player.GetDeckCardCount(); ++i)
    {
        const auto card = player.GetDeckCardAt(i);

        if (card && !card->IsUpgraded())
        {
            upgradeableCardIndices.push_back(i);
        }
    }

    const bool canHeal = player.GetCurrentHealth() < player.GetMaxHealth();

    const bool canUpgrade = !upgradeableCardIndices.empty();

    if (!canHeal && !canUpgrade)
    {
        std::cout << "There is nothing to do here.\n";
        return;
    }

    while (true)
    {
        std::cout << "\n========== REST ROOM ==========\n";

        std::cout << "Player HP: " << player.GetCurrentHealth() << '/' << player.GetMaxHealth() << '\n';

        std::cout << "\nAvailable actions:\n";

        if (canHeal)
        {
            std::cout << "1. Restore health (" << HEAL_PERCENT << "% of maximum health)\n";
        }

        if (canUpgrade)
        {
            std::cout << "2. Upgrade a card\n";
        }

        std::cout << "0. Leave\n";
        std::cout << "\nChoose an action: ";

        int choice{};

        if (!ui::ConsoleInput::ReadInteger(std::cin, choice))
        {
            if (std::cin.eof())
            {
                return;
            }

            std::cout << "Invalid input. Enter a number.\n";
            continue;
        }

        if (choice == 0)
        {
            std::cout << "Leaving the resting place.\n";
            return;
        }

        if (choice == 1 && canHeal)
        {
            const int healAmount = std::max(1, player.GetMaxHealth() * HEAL_PERCENT / 100);

            const int previousHealth = player.GetCurrentHealth();

            player.Heal(healAmount);

            std::cout << "Restored " << player.GetCurrentHealth() - previousHealth  << " health.\n";

            return;
        }

        if (choice == 2 && canUpgrade)
        {
            std::cout << "\n========== UPGRADEABLE CARDS ==========\n";

            for (std::size_t i = 0; i < upgradeableCardIndices.size(); i++)
            {
                const auto card = player.GetDeckCardAt(upgradeableCardIndices[i]);

                if (card)
                {
                    std::cout << "\n[" << i + 1 << "]\n";
                    std::cout << *card << '\n';
                }
            }

            std::cout << "\nChoose a card to upgrade (0 to go back): ";

            int cardChoice{};

            if (!ui::ConsoleInput::ReadInteger(std::cin, cardChoice))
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
                continue;
            }

            if (cardChoice < 1 || cardChoice > static_cast<int>(upgradeableCardIndices.size()))
            {
                std::cout << "Invalid card selection.\n";
                continue;
            }

            const int deckIndex = upgradeableCardIndices[static_cast<std::size_t>(cardChoice - 1)];

            const auto card = player.GetDeckCardAt(deckIndex);

            if (!card || card->IsUpgraded())
            {
                std::cout << "This card can no longer be upgraded.\n";
                continue;
            }

            if (card->Upgrade())
            {
                std::cout << "Card upgraded successfully!\n";
            }

            return;
        }

        std::cout << "Invalid action.\n";
    }
}

}