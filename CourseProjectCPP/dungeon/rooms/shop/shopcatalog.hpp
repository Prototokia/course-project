#pragma once

#include "dungeon/rooms/shop/offer.hpp"
#include "entities/player.hpp"

#include <cstddef>
#include <vector>

namespace dungeon
{

class ShopCatalog final
{
public:
    static constexpr int CARD_PRICE = 50;
    static constexpr int CARD_REMOVAL_PRICE = 50;
    static constexpr std::size_t OFFER_COUNT = 5;

private:
    std::vector<Offer> m_offers;

public:
    ShopCatalog();

    ShopCatalog(const ShopCatalog&) = delete;
    ShopCatalog& operator=(const ShopCatalog&) = delete;

    ShopCatalog(ShopCatalog&&) noexcept = default;
    ShopCatalog& operator=(ShopCatalog&&) noexcept = default;

    [[nodiscard]]
    std::size_t GetOfferCount() const noexcept
    {
        return m_offers.size();
    }

    [[nodiscard]]
    const Offer* GetOffer(std::size_t index) const noexcept
    {
        if (index >= m_offers.size())
        {
            return nullptr;
        }

        return &m_offers[index];
    }

    [[nodiscard]]
    bool IsInStock(std::size_t index) const noexcept
    {
        const Offer* offer = GetOffer(index);

        return offer && offer->IsInStock();
    }

    bool TryPurchase(std::size_t offerIndex, entities::Player& player);

    bool TryRemoveCard(int cardIndex, entities::Player& player);
};

}