#include "dungeon/rooms/shop/shoproom.hpp"

#include "cards/basecard.hpp"
#include "ui/consoleinput.hpp"
#include "utils/consolecolor.hpp"

#include <iostream>
#include <string>
#include <string_view>

namespace dungeon
{

void ShopRoom::Interact(entities::Player& player)
{
    if (IsVisited())
    {
        std::cout << "This shop has already been visited.\n";
        return;
    }

    MarkVisited();

    const std::string border(78, '=');
    const int removeCardChoice = static_cast<int>(m_catalog.GetOfferCount()) + 1;

    std::string statusMessage;

    auto renderHeader = [&](std::string_view section)
        {
            utils::console::Clear();

            std::cout << utils::console::CYAN << border << '\n'
                << utils::console::RESET;

            std::cout << utils::console::BOLD << utils::console::MAGENTA
                << "\n                         MERCHANT'S SHOP\n"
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

            std::cout << "\n    " << card.GetTextAbility() << "\n";
        };

    while (true)
    {
        renderHeader("AVAILABLE OFFERS");

        for (std::size_t i = 0; i < m_catalog.GetOfferCount(); ++i)
        {
            const Offer* offer = m_catalog.GetOffer(i);

            if (!offer)
            {
                continue;
            }

            std::cout << utils::console::CYAN << "\n----------------------------------------\n"
                << utils::console::RESET;

            printCard(i, offer->GetCard());

            std::cout << "    Price: " << utils::console::YELLOW
                << offer->GetPrice() << " gold"
                << utils::console::RESET
                << "  |  Stock: " << offer->GetStock();

            if (!offer->IsInStock())
            {
                std::cout << "  |  " << utils::console::RED
                    << "SOLD OUT" << utils::console::RESET;
            }
            else if (player.GetCoins() < offer->GetPrice())
            {
                std::cout << "  |  " << utils::console::RED
                    << "NOT ENOUGH GOLD" << utils::console::RESET;
            }

            std::cout << '\n';
        }

        std::cout << utils::console::CYAN << "\n----------------------------------------\n"
            << utils::console::RESET;

        std::cout << "\n[" << removeCardChoice << "] "
            << utils::console::MAGENTA << "Remove a card from your deck"
            << utils::console::RESET
            << "  |  " << utils::console::YELLOW
            << ShopCatalog::CARD_REMOVAL_PRICE << " gold"
            << utils::console::RESET << '\n';

        std::cout << "\n[0] Leave shop\n";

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

        if (choice == 0)
        {
            utils::console::Clear();

            std::cout << utils::console::GREEN
                << utils::console::BOLD
                << "Leaving shop.\n"
                << utils::console::RESET;

            return;
        }

        if (choice >= 1 &&
            choice <= static_cast<int>(m_catalog.GetOfferCount()))
        {
            const std::size_t offerIndex = static_cast<std::size_t>(choice - 1);
            const Offer* offer = m_catalog.GetOffer(offerIndex);

            if (!offer || !offer->IsInStock())
            {
                statusMessage = "This offer is sold out.";
            }
            else if (player.GetCoins() < offer->GetPrice())
            {
                statusMessage = "Not enough gold.";
            }
            else if (m_catalog.TryPurchase(offerIndex, player))
            {
                statusMessage = "Card purchased successfully!";
            }
            else
            {
                statusMessage = "Purchase failed.";
            }

            continue;
        }

        if (choice == removeCardChoice)
        {
            const int deckCardCount = player.GetDeckCardCount();

            if (deckCardCount == 0)
            {
                statusMessage = "Your deck is empty.";
                continue;
            }

            std::string deckStatus;

            while (true)
            {
                renderHeader("YOUR DECK");

                for (int i = 0; i < player.GetDeckCardCount(); ++i)
                {
                    const auto card = player.GetDeckCardAt(i);

                    if (card)
                    {
                        printCard(static_cast<std::size_t>(i), *card);
                        std::cout << '\n';
                    }
                }

                std::cout << utils::console::CYAN
                    << "----------------------------------------\n"
                    << utils::console::RESET;

                std::cout << "Card removal price: "
                    << utils::console::YELLOW
                    << ShopCatalog::CARD_REMOVAL_PRICE << " gold"
                    << utils::console::RESET << '\n';

                if (!deckStatus.empty())
                {
                    std::cout << '\n' << utils::console::YELLOW
                        << deckStatus << utils::console::RESET << '\n';

                    deckStatus.clear();
                }

                std::cout << "\n[0] Cancel\n";
                std::cout << "\nChoose a card to remove: ";

                int cardChoice{};

                if (!ui::ConsoleInput::ReadInteger(std::cin, cardChoice))
                {
                    deckStatus = "Invalid input.";
                    continue;
                }

                if (cardChoice == 0)
                {
                    statusMessage = "Card removal cancelled.";
                    break;
                }

                if (cardChoice < 1 || cardChoice > player.GetDeckCardCount())
                {
                    deckStatus = "Invalid card selection.";
                    continue;
                }

                if (player.GetCoins() < ShopCatalog::CARD_REMOVAL_PRICE)
                {
                    deckStatus = "Not enough gold.";
                    continue;
                }

                if (m_catalog.TryRemoveCard(cardChoice - 1, player))
                {
                    statusMessage = "Card removed successfully!";
                    break;
                }

                deckStatus = "Failed to remove card.";
            }

            continue;
        }

        statusMessage = "Invalid shop selection.";
    }
}

}