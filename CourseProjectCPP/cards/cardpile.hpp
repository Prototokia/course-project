#pragma once

#include "basecard.hpp"

#include <iostream>
#include <cstdint>
#include <random>
#include <algorithm>
#include <vector>
#include <memory>
#include <span>

namespace cards
{

class CardPile
{
public:
	enum class CardPileType
	{
		eNone,
		eDeck,
		eHand,
		eDiscard,
		eDraw,
	};
private:
	std::vector<std::weak_ptr<BaseCard>> m_cards ;

	CardPileType m_type{ CardPileType::eNone };

	void RemoveExpiredCards();

public:
	CardPile(CardPileType cardPileType, int capacity);

	CardPile()                           = delete;
	CardPile(const CardPile&)            = delete;
	CardPile(CardPile&&)                 = delete;
	CardPile& operator=(const CardPile&) = delete;
	CardPile& operator=(CardPile&&)      = delete;

	~CardPile() noexcept = default;

	void Shuffle();
	void AddCard(std::weak_ptr<BaseCard> card);
	std::weak_ptr<BaseCard> RemoveCardAt(int index);
	std::weak_ptr<BaseCard> DrawCard();
	void Clear() noexcept;

	[[nodiscard]] std::weak_ptr<BaseCard> GetCardAt(int index) const
	{
		if (index < 0)
		{
			return {};
		}

		int currentIndex = 0;

		for (const auto& card : m_cards)
		{
			if (card.expired())
			{
				continue;
			}

			if (currentIndex == index)
			{
				return card;
			}

			++currentIndex;
		}

		return {};
	}

	[[nodiscard]] int GetCount() const
	{
		return static_cast<int>(std::ranges::count_if(
				m_cards,
				[](const std::weak_ptr<BaseCard>& card)
				{
					return !card.expired();
				}
			));
	}

	[[nodiscard]] int GetCapacity() const
	{
		return static_cast<int>(m_cards.capacity());
	}

	[[nodiscard]] std::span<const std::weak_ptr<BaseCard>> GetCards() const
	{
		return m_cards;
	}

	[[nodiscard]] CardPileType GetCardPileType() const
	{
		return m_type;
	}

	void SetCardPileType(CardPileType cardPileType)
	{
		m_type = cardPileType;
	}
};

} // namespace cards