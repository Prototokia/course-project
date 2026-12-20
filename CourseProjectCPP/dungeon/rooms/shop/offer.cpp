#include "dungeon/rooms/shop/offer.hpp"

#include "entities/player.hpp"

#include <stdexcept>
#include <utility>

namespace dungeon
{

Offer::Offer(std::unique_ptr<cards::BaseCard> cardPrototype, int price, std::size_t stock)
    : m_cardPrototype{ std::move(cardPrototype) }
    , m_price{ price }
    , m_stock{ stock }
{
    if (!m_cardPrototype)
    {
        throw std::invalid_argument("Offer card cannot be null.");
    }

    if (price < 0)
    {
        throw std::invalid_argument("Offer price cannot be negative.");
    }
}

bool Offer::TryPurchase(entities::Player& player)
{
    if (!IsInStock() || player.GetCoins() < m_price)
    {
        return false;
    }

    auto purchasedCard = m_cardPrototype->Clone();

    if (!purchasedCard)
    {
        return false;
    }

    std::shared_ptr<cards::BaseCard> ownedCard{
        std::move(purchasedCard)
    };

    if (!player.TrySpendCoins(m_price))
    {
        return false;
    }

    player.AddCardToDeck(ownedCard);

    --m_stock;

    return true;
}

}