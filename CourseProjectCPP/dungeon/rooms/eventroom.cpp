#include "dungeon/rooms/eventroom.hpp"

#include "cards/basecard.hpp"
#include "cards/cardfactory.hpp"
#include "dungeon/rooms/combatroom.hpp"
#include "entities/enemies/enemyfactory.hpp"
#include "events/eventaction.hpp"
#include "events/eventfactory.hpp"
#include "ui/consoleinput.hpp"
#include "utils/consolecolor.hpp"

#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace dungeon
{

void EventRoom::Interact(entities::Player& player)
{
    if (IsVisited())
    {
        std::cout << "This event room has already been visited.\n";
        return;
    }

    MarkVisited();

    auto event = events::EventFactory::CreateRandom();

    const std::string border(78, '=');
    std::string statusMessage;

    auto renderHeader = [&](std::string_view section)
        {
            utils::console::Clear();

            std::cout << utils::console::CYAN << border << '\n'
                << utils::console::RESET;

            std::cout << utils::console::BOLD << utils::console::MAGENTA
                << "\n                         RANDOM EVENT\n"
                << utils::console::RESET;

            std::cout << utils::console::BOLD << "                         "
                << event->GetDescription() << '\n';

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

            std::cout << '[' << index + 1 << "] "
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

    while (!event->IsCompleted())
    {
        renderHeader("AVAILABLE OPTIONS");

        const auto availableOptions = event->FindAvailableOptions(player);

        if (availableOptions.empty())
        {
            std::cout << "No available event options.\n";
            return;
        }

        for (std::size_t i = 0; i < availableOptions.size(); i++)
        {
            const auto* option = event->GetOption(availableOptions[i]);

            if (!option)
            {
                continue;
            }

            std::cout << utils::console::CYAN << '[' << i + 1 << ']'
                << utils::console::RESET << " "
                << option->GetDescription() << '\n';
        }

        if (!statusMessage.empty())
        {
            std::cout << '\n' << utils::console::YELLOW
                << statusMessage << utils::console::RESET << '\n';

            statusMessage.clear();
        }

        std::cout << "\nChoose an option: ";

        int choice{};

        if (!ui::ConsoleInput::ReadInteger(std::cin, choice))
        {
            statusMessage = "Invalid input.";
            continue;
        }

        if (choice < 1 || choice > static_cast<int>(availableOptions.size()))
        {
            statusMessage = "Invalid option.";
            continue;
        }

        const std::size_t optionIndex =
            availableOptions[static_cast<std::size_t>(choice - 1)];

        const auto* selectedOption = event->GetOption(optionIndex);

        if (!selectedOption)
        {
            statusMessage = "Selected option is unavailable.";
            continue;
        }

        std::optional<std::size_t> cardIndex;

        if (selectedOption->RequiresCardSelection())
        {
            const int deckSize = player.GetDeckCardCount();

            if (deckSize <= 0)
            {
                std::cout << "Your deck is empty.\n";
                return;
            }

            std::string cardStatus;

            while (true)
            {
                renderHeader("YOUR DECK");

                for (int i = 0; i < deckSize; i++)
                {
                    const auto card = player.GetDeckCardAt(i);

                    if (card)
                    {
                        printCard(static_cast<std::size_t>(i), *card);
                    }
                }

                if (!cardStatus.empty())
                {
                    std::cout << utils::console::YELLOW
                        << cardStatus << utils::console::RESET << "\n\n";

                    cardStatus.clear();
                }

                std::cout << "Choose a card (0 to cancel): ";

                int cardChoice{};

                if (!ui::ConsoleInput::ReadInteger(std::cin, cardChoice))
                {
                    cardStatus = "Invalid input.";
                    continue;
                }

                if (cardChoice == 0)
                {
                    break;
                }

                if (cardChoice < 1 || cardChoice > deckSize)
                {
                    cardStatus = "Invalid card selection.";
                    continue;
                }

                if (!player.GetDeckCardAt(cardChoice - 1))
                {
                    cardStatus = "Selected card is unavailable.";
                    continue;
                }

                cardIndex = static_cast<std::size_t>(cardChoice - 1);
                break;
            }

            if (!cardIndex)
            {
                statusMessage = "Card selection cancelled.";
                continue;
            }
        }

        const auto action = event->SelectOption(
            optionIndex,
            player,
            cardIndex
        );

        if (!action)
        {
            statusMessage = "Failed to execute event option.";
            continue;
        }

        switch (*action)
        {
        case events::EventAction::eNone:
        {
            utils::console::Clear();

            std::cout << utils::console::GREEN << utils::console::BOLD
                << "\nEVENT COMPLETED!\n"
                << utils::console::RESET;

            std::cout << "Player HP: " << player.GetCurrentHealth() << '/' << player.GetMaxHealth() << '\n';

            std::cout << "Coins: " << player.GetCoins() << '\n';

            return;
        }

        case events::EventAction::eStartWitchCombat:
        {
            std::vector<std::unique_ptr<entities::Enemy>> enemies;

            enemies.push_back(entities::EnemyFactory::Create("witch"));

            CombatRoom combatRoom{ std::move(enemies) };

            combatRoom.Interact(player);

            return;
        }

        case events::EventAction::eCardReward:
        {
            auto cardOptions = cards::CardFactory::CreateRandomSelection(3);

            if (cardOptions.empty())
            {
                std::cout << "Failed to generate card reward.\n";
                return;
            }

            std::string rewardStatus;

            while (true)
            {
                utils::console::Clear();

                std::cout << utils::console::CYAN << border << '\n'
                    << utils::console::RESET;

                std::cout << utils::console::BOLD << utils::console::YELLOW
                    << "\n                         TREASURE REWARD\n"
                    << utils::console::RESET;

                std::cout << utils::console::CYAN << border << "\n\n"
                    << utils::console::RESET;

                std::cout << "Choose one card to add to your deck:\n\n";

                for (std::size_t i = 0; i < cardOptions.size(); ++i)
                {
                    if (cardOptions[i])
                    {
                        printCard(i, *cardOptions[i]);
                    }
                }

                if (!rewardStatus.empty())
                {
                    std::cout << utils::console::YELLOW
                        << rewardStatus << utils::console::RESET << "\n\n";

                    rewardStatus.clear();
                }

                std::cout << "Choose a card (1-" << cardOptions.size() << "): ";

                int cardChoice{};

                if (!ui::ConsoleInput::ReadInteger(std::cin, cardChoice))
                {
                    rewardStatus = "Invalid input.";
                    continue;
                }

                if (cardChoice < 1 ||
                    cardChoice > static_cast<int>(cardOptions.size()))
                {
                    rewardStatus = "Invalid card selection.";
                    continue;
                }

                auto& selectedOption =
                    cardOptions[static_cast<std::size_t>(cardChoice - 1)];

                if (!selectedOption)
                {
                    rewardStatus = "Selected card is unavailable.";
                    continue;
                }

                std::shared_ptr<cards::BaseCard> selectedCard{
                    std::move(selectedOption)
                };

                player.AddCardToDeck(selectedCard);

                std::cout << '\n' << utils::console::GREEN
                    << utils::console::BOLD
                    << "CARD ADDED TO YOUR DECK!\n"
                    << utils::console::RESET;

                std::cout << "Current deck size: " << player.GetDeckCardCount() << '\n';

                return;
            }
        }
        }
    }
}

}