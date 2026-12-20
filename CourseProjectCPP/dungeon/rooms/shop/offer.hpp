#pragma once

#include "cards/basecard.hpp"
#include "entities/player.hpp"

#include <cstddef>
#include <memory>

namespace dungeon
{

class Offer final
{
private:
    std::unique_ptr<cards::BaseCard> m_cardPrototype;
    int m_price{ 0 };
    std::size_t m_stock{ 0 };

public:
    Offer(std::unique_ptr<cards::BaseCard> cardPrototype, int price, std::size_t stock);

    Offer(const Offer&) = delete;
    Offer& operator=(const Offer&) = delete;

    Offer(Offer&&) noexcept = default;
    Offer& operator=(Offer&&) noexcept = default;

    [[nodiscard]] const cards::BaseCard& GetCard() const noexcept
    {
        return *m_cardPrototype;
    }

    [[nodiscard]] int GetPrice() const noexcept
    {
        return m_price;
    }

    [[nodiscard]] std::size_t GetStock() const noexcept
    {
        return m_stock;
    }

    [[nodiscard]] bool IsInStock() const noexcept
    {
        return m_stock > 0;
    }

    bool TryPurchase(entities::Player& player);
};

}#pragma once
