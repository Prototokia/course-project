#include "dungeon/rooms/restroom.hpp"

#include "cards/basecard.hpp"
#include "ui/consoleinput.hpp"
#include "utils/consolecolor.hpp"

#include <algorithm>
#include <iostream>
#include <string>
#include <string_view>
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

    for (int i = 0; i < player.GetDeckCardCount(); i++)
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
        utils::console::Clear();

        std::cout << utils::console::YELLOW
            << "There is nothing to do here.\n"
            << utils::console::RESET;

        return;
    }

    const std::string border(78, '=');
    std::string statusMessage;

    auto renderHeader = [&](std::string_view section)
        {
            utils::console::Clear();

            std::cout << utils::console::CYAN << border << '\n'
                << utils::console::RESET;

            std::cout << utils::console::BOLD << utils::console::GREEN
                << "\n                         RESTING PLACE\n"
                << utils::console::RESET;

            std::cout << utils::console::CYAN << border << '\n'
                << utils::console::RESET;

            const int health = player.GetCurrentHealth();
            const int maxHealth = player.GetMaxHealth();

            const auto healthColor = health <= maxHealth / 4
                ? utils::console::RED
                : health <= maxHealth / 2
                ? utils::console::YELLOW
                : utils::console::GREEN;

            std::cout << "\nPLAYER  HP: " << healthColor
                << health << '/' << maxHealth << utils::console::RESET
                << "  |  COINS: " << utils::console::YELLOW
                << player.GetCoins() << utils::console::RESET << "\n\n";

            if (!section.empty())
            {
                std::cout << utils::console::BOLD << utils::console::CYAN
                    << section << utils::console::RESET << "\n\n";
            }
        };

    auto printCard = [](std::size_t index, const cards::BaseCard& card)
        {
            std::string_view typeName;
            std::string_view typeColor;

            switch (card.GetCardType())
            {
            case cards::BaseCard::CardType::eAttack:
                typeName = "ATTACK";
                typeColor = utils::console::RED;
                break;

            case cards::BaseCard::CardType::eSkill:
                typeName = "SKILL";
                typeColor = utils::console::BLUE;
                break;

            case cards::BaseCard::CardType::eTalent:
                typeName = "TALENT";
                typeColor = utils::console::MAGENTA;
                break;

            default:
                typeName = "UNKNOWN";
                typeColor = utils::console::GRAY;
                break;
            }

            std::cout << utils::console::CYAN << '[' << index + 1 << ']'
                << utils::console::RESET << ' '
                << typeColor << utils::console::BOLD
                << card.GetName() << utils::console::RESET
                << "  |  " << typeColor << typeName
                << utils::console::RESET
                << "  |  " << card.GetCost() << " MANA";

            if (card.IsUpgraded())
            {
                std::cout << "  |  " << utils::console::GREEN
                    << "UPGRADED" << utils::console::RESET;
            }

            std::cout << "\n    " << card.GetTextAbility() << "\n\n";
        };

    while (true)
    {
        renderHeader("AVAILABLE ACTIONS");

        if (canHeal)
        {
            std::cout << utils::console::GREEN
                << "[1] Restore health"
                << utils::console::RESET
                << "  |  " << HEAL_PERCENT
                << "% of maximum health\n";
        }

        if (canUpgrade)
        {
            std::cout << utils::console::BLUE
                << "[2] Upgrade a card"
                << utils::console::RESET
                << "  |  " << upgradeableCardIndices.size()
                << " available\n";
        }

        std::cout << "\n[0] Leave\n";

        if (!statusMessage.empty())
        {
            std::cout << '\n' << utils::console::YELLOW
                << statusMessage << utils::console::RESET << '\n';

            statusMessage.clear();
        }

        std::cout << "\nChoose an action: ";

        int choice{};

        if (!ui::ConsoleInput::ReadInteger(std::cin, choice))
        {
            statusMessage = "Invalid input.";
            continue;
        }

        if (choice == 0)
        {
            utils::console::Clear();

            std::cout << utils::console::GREEN
                << "Leaving the resting place.\n"
                << utils::console::RESET;

            return;
        }

        if (choice == 1 && canHeal)
        {
            const int healAmount =
                std::max(1, player.GetMaxHealth() * HEAL_PERCENT / 100);

            const int previousHealth = player.GetCurrentHealth();

            player.Heal(healAmount);

            const int restoredHealth =
                player.GetCurrentHealth() - previousHealth;

            renderHeader("REST COMPLETE");

            std::cout << utils::console::GREEN << utils::console::BOLD
                << "Health restored!\n"
                << utils::console::RESET;

            std::cout << "Restored: " << restoredHealth << " HP\n";
            std::cout << "Current HP: " << player.GetCurrentHealth()
                << '/' << player.GetMaxHealth() << '\n';

            return;
        }

        if (choice == 2 && canUpgrade)
        {
            std::string cardStatus;

            while (true)
            {
                renderHeader("UPGRADEABLE CARDS");

                for (std::size_t i = 0; i < upgradeableCardIndices.size(); i++)
                {
                    const auto card =
                        player.GetDeckCardAt(upgradeableCardIndices[i]);

                    if (card)
                    {
                        printCard(i, *card);
                    }
                }

                if (!cardStatus.empty())
                {
                    std::cout << utils::console::YELLOW << cardStatus << utils::console::RESET << "\n\n";

                    cardStatus.clear();
                }

                std::cout << "[0] Cancel\n";
                std::cout << "\nChoose a card to upgrade: ";

                int cardChoice{};

                if (!ui::ConsoleInput::ReadInteger(std::cin, cardChoice))
                {
                    cardStatus = "Invalid input.";
                    continue;
                }

                if (cardChoice == 0)
                {
                    statusMessage = "Card upgrade cancelled.";
                    break;
                }

                if (cardChoice < 1 || cardChoice > static_cast<int>(upgradeableCardIndices.size()))
                {
                    cardStatus = "Invalid card selection.";
                    continue;
                }

                const int deckIndex = upgradeableCardIndices[static_cast<std::size_t>(cardChoice - 1)];

                const auto card = player.GetDeckCardAt(deckIndex);

                if (!card || card->IsUpgraded())
                {
                    cardStatus = "This card can no longer be upgraded.";
                    continue;
                }

                if (card->Upgrade())
                {
                    renderHeader("UPGRADE COMPLETE");

                    std::cout << utils::console::GREEN << utils::console::BOLD
                        << "Card upgraded successfully!\n"
                        << utils::console::RESET << '\n';

                    printCard(static_cast<std::size_t>(cardChoice - 1), *card);

                    return;
                }

                cardStatus = "Failed to upgrade card.";
            }

            continue;
        }

        statusMessage = "Invalid action.";
    }
}

}