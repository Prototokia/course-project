#include "cardpile.hpp"

#include <algorithm>
#include <cstddef>
#include <random>
#include <stdexcept>
#include <utility>

namespace cards
{

CardPile::CardPile(CardPileType cardPileType, int capacity)
	: m_type{ cardPileType }
{
	if (capacity < 0)
	{
		throw std::invalid_argument("Card pile capacity cannot be negative.");
	}

	m_cards.reserve(static_cast<std::size_t>(capacity));
}

void CardPile::RemoveExpiredCards()
{
	std::erase_if(
		m_cards,
		[](const std::weak_ptr<BaseCard>& card)
		{
			return card.expired();
		}
	);
}

void CardPile::AddCard(std::weak_ptr<BaseCard> card)
{
	if (card.expired()) 
	{
		return;
	}

	RemoveExpiredCards();

	m_cards.push_back(std::move(card));
}

std::weak_ptr<BaseCard> CardPile::RemoveCardAt(int index)
{
	RemoveExpiredCards();

	if (index < 0 || static_cast<std::size_t>(index) >= m_cards.size()) return {};

	const auto position = static_cast<std::size_t>(index);

	auto removedCard = std::move(m_cards[position]);

	m_cards.erase(m_cards.begin() + index);

	return removedCard;
}

std::weak_ptr<BaseCard> CardPile::DrawCard()
{
	RemoveExpiredCards();

	if (m_cards.empty())
	{
		return {};
	}

	auto drawCard = std::move(m_cards.back());

	m_cards.pop_back();

	return drawCard;
}

void CardPile::Shuffle()
{
	RemoveExpiredCards();

	constexpr std::size_t minCardsToShuffle = 2;

	if (m_cards.size() < minCardsToShuffle)
	{
		return;
	}

	std::random_device randomDevice;
	std::mt19937 generator{ randomDevice() };

	std::shuffle(m_cards.begin(), m_cards.end(), generator);
}

void CardPile::Clear() noexcept
{
	m_cards.clear();
}

} // namespace cards