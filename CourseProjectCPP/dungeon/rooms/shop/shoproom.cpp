#include "dungeon/rooms/shop/shoproom.hpp"
#include "ui/consoleinput.hpp"

#include <iostream>
#include <limits>

namespace dungeon
{

void ShopRoom::Interact(entities::Player& player)
{
    MarkVisited();

    const int removeCardChoice =
        static_cast<int>(m_catalog.GetOfferCount()) + 1;

    while (true)
    {
        std::cout << "\n========== SHOP ==========\n";
        std::cout << "Your coins: " << player.GetCoins() << '\n';

        for (std::size_t i = 0; i < m_catalog.GetOfferCount(); ++i)
        {
            const Offer* offer = m_catalog.GetOffer(i);

            if (!offer)
            {
                continue;
            }

            std::cout << "\n[" << i + 1 << "] "
                << offer->GetCard().GetName() << '\n';

            std::cout << offer->GetCard() << '\n';

            std::cout << "Price: " << offer->GetPrice() << " gold\n";
            std::cout << "Stock: " << offer->GetStock() << '\n';

            if (!offer->IsInStock())
            {
                std::cout << "SOLD OUT\n";
            }
        }

        std::cout << "\n[" << removeCardChoice << "] " << "Remove a card from your deck (" << ShopCatalog::CARD_REMOVAL_PRICE << " gold)\n";

        std::cout << "[0] Leave shop\n";
        std::cout << "\nChoose an option: ";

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
            std::cout << "Leaving shop.\n";
            return;
        }

        if (choice >= 1
            && choice <= static_cast<int>(m_catalog.GetOfferCount()))
        {
            const std::size_t offerIndex = static_cast<std::size_t>(choice - 1);

            if (m_catalog.TryPurchase(offerIndex, player))
            {
                std::cout << "Card purchased successfully.\n";
            }
            else
            {
                std::cout << "Purchase failed. Check your coins and stock.\n";
            }

            continue;
        }

        if (choice == removeCardChoice)
        {
            const int deckCardCount = player.GetDeckCardCount();

            if (deckCardCount == 0)
            {
                std::cout << "Your deck is empty.\n";
                continue;
            }

            std::cout << "\n========== YOUR DECK ==========\n";

            for (int i = 0; i < deckCardCount; ++i)
            {
                const auto card = player.GetDeckCardAt(i);

                if (card)
                {
                    std::cout << "\n[" << i + 1 << "]\n";
                    std::cout << *card << '\n';
                }
            }

            std::cout << "\nEnter card number to remove (0 to cancel): ";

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

            if (cardChoice < 1 || cardChoice > deckCardCount)
            {
                std::cout << "Invalid card number.\n";
                continue;
            }

            if (m_catalog.TryRemoveCard(cardChoice - 1, player))
            {
                std::cout << "Card removed successfully.\n";
            }
            else
            {
                std::cout << "Removal failed. Check your coins.\n";
            }

            continue;
        }

        std::cout << "Invalid shop option.\n";
    }
}

}