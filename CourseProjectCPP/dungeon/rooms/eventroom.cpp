#include "dungeon/rooms/eventroom.hpp"

#include "events/eventfactory.hpp"
#include "events/eventaction.hpp"

#include "cards/cardfactory.hpp"

#include "entities/enemies/enemyfactory.hpp"

#include "dungeon/rooms/combatroom.hpp"

#include "ui/consoleinput.hpp"

#include <iostream>
#include <memory>
#include <optional>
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

    std::cout << "\n========== RANDOM EVENT ==========\n";
    std::cout << event->GetDescription() << "\n";

    while (!event->IsCompleted())
    {
        const auto availableOptions =
            event->FindAvailableOptions(player);

        if (availableOptions.empty())
        {
            std::cout << "No available event options.\n";
            return;
        }

        std::cout << "\nAvailable options:\n";

        for (std::size_t i = 0; i < availableOptions.size(); ++i)
        {
            const auto* option = event->GetOption(availableOptions[i]);

            std::cout << i + 1 << ". "
                << option->GetDescription() << '\n';
        }

        std::cout << "\nChoose an option: ";

        int choice{};

        if (!ui::ConsoleInput::ReadInteger(std::cin, choice))
        {
            if (std::cin.eof())
            {
                return;
            }

            std::cout << "Invalid input.\n";
            continue;
        }

        if (choice < 1
            || choice > static_cast<int>(availableOptions.size()))
        {
            std::cout << "Invalid option.\n";
            continue;
        }

        const std::size_t optionIndex =
            availableOptions[static_cast<std::size_t>(choice - 1)];

        const auto* selectedOption = event->GetOption(optionIndex);

        std::optional<std::size_t> cardIndex;

        if (selectedOption->RequiresCardSelection())
        {
            std::cout << "\n========== YOUR DECK ==========\n";

            for (int i = 0; i < player.GetDeckCardCount(); ++i)
            {
                const auto card = player.GetDeckCardAt(i);

                if (card)
                {
                    std::cout << "\n[" << i + 1 << "]\n";
                    std::cout << *card << '\n';
                }
            }

            std::cout << "\nChoose a card: ";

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

            if (cardChoice < 1
                || cardChoice > player.GetDeckCardCount())
            {
                std::cout << "Invalid card selection.\n";
                continue;
            }

            cardIndex = static_cast<std::size_t>(cardChoice - 1);
        }

        const auto action = event->SelectOption(
            optionIndex,
            player,
            cardIndex
        );

        if (!action)
        {
            std::cout << "Failed to execute event option.\n";
            continue;
        }

        switch (*action)
        {
        case events::EventAction::eNone:

            std::cout << "\nEvent completed.\n";
            return;

        case events::EventAction::eStartWitchCombat:
        {
            std::cout << "\nThe witch challenges you to combat!\n";

            std::vector<std::unique_ptr<entities::Enemy>> enemies;

            enemies.push_back(entities::EnemyFactory::Create("witch"));

            CombatRoom combatRoom{ std::move(enemies) };

            combatRoom.Interact(player);

            return;
        }

        case events::EventAction::eCardReward:
        {
            std::cout << "\n========== TREASURE REWARD ==========\n";

            auto cardOptions = cards::CardFactory::CreateRandomSelection(3);

            for (std::size_t i = 0; i < cardOptions.size(); ++i)
            {
                std::cout << "\n[" << i + 1 << "]\n";
                std::cout << *cardOptions[i] << '\n';
            }

            while (true)
            {
                std::cout << "\nChoose a card (1-" << cardOptions.size() << "): ";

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

                if (cardChoice < 1 || cardChoice > static_cast<int>(cardOptions.size()))
                {
                    std::cout << "Invalid card selection.\n";
                    continue;
                }

                std::shared_ptr<cards::BaseCard> selectedCard{
                    std::move(cardOptions[static_cast<std::size_t>(cardChoice - 1)])
                };

                player.AddCardToDeck(selectedCard);

                std::cout << "\nCard added to your deck!\n";

                return;
            }
        }

        }
    }
}

}