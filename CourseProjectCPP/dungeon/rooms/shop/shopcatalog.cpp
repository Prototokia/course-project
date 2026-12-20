#include "dungeon/rooms/shop/shopcatalog.hpp"

#include "cards/cardfactory.hpp"

#include <algorithm>
#include <array>
#include <random>
#include <string_view>

namespace dungeon
{

ShopCatalog::ShopCatalog()
{
    static constexpr std::array<std::string_view, 14> CARD_IDS{
        "mana-ray",
        "fireball",
        "barrier",
        "magic-intuition",
        "mana-flash",
        "clone",
        "comet",
        "ice-spear",
        "skillful-barrier",
        "fractal",
        "fire-storm",
        "healing",
        "doom-stars",
        "soul-siphon"
    };

    auto shuffledCardIds = CARD_IDS;

    std::mt19937 generator{ std::random_device{}() };

    std::shuffle(shuffledCardIds.begin(), shuffledCardIds.end(), generator);

    m_offers.reserve(OFFER_COUNT);

    for (std::size_t i = 0; i < OFFER_COUNT; i++)
    {
        m_offers.emplace_back(cards::CardFactory::Create(shuffledCardIds[i]), CARD_PRICE, 1);
    }
}

bool ShopCatalog::TryPurchase(std::size_t offerIndex, entities::Player& player)
{
    if (offerIndex >= m_offers.size())
    {
        return false;
    }

    return m_offers[offerIndex].TryPurchase(player);
}

bool ShopCatalog::TryRemoveCard(int cardIndex, entities::Player& player)
{
    if (cardIndex < 0 || cardIndex >= player.GetDeckCardCount())
    {
        return false;
    }

    if (!player.GetDeckCardAt(cardIndex))
    {
        return false;
    }

    if (!player.TrySpendCoins(CARD_REMOVAL_PRICE))
    {
        return false;
    }

    if (!player.RemoveCardFromDeck(cardIndex))
    {
        player.GainCoins(CARD_REMOVAL_PRICE);
        return false;
    }

    return true;
}

}