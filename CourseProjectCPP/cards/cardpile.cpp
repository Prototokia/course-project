#include "cardpile.hpp"

namespace
{
	template <typename... Handlers>
	struct Overloaded : Handlers...
	{
		using Handlers::operator()...;
	};

	template <typename... Handlers>
	Overloaded(Handlers...) -> Overloaded<Handlers...>;
}

namespace cards
{

CardPile::CardPile(CardPileType cardPileType, std::int32_t capacity)
	: m_type{ cardPileType }
{
	m_cards.reserve(static_cast<std::size_t>(capacity > 0 ? capacity : 1));
}

void CardPile::AddCard(std::weak_ptr<BaseCard> card)
{
	if (card.expired()) {
		std::cout << "Cannot add null or expired card\n";

		return;
	}

	m_cards.push_back(std::move(card));
}

std::weak_ptr<BaseCard> CardPile::RemoveCardAt(std::int32_t index)
{
	if (index < 0 || static_cast<std::size_t>(index) >= m_cards.size()) return {};

	auto removedCard = std::move(m_cards[static_cast<std::size_t>(index)]);

	m_cards.erase(m_cards.begin() + index);

	return removedCard;
}

std::weak_ptr<BaseCard> CardPile::DrawCard()
{
	if (m_cards.empty())
	{
		std::cout << "The card pile is empty.\n";

		return {};
	}

	auto drawCard = std::move(m_cards.back());

	m_cards.pop_back();

	return drawCard;
}

void CardPile::Shuffle()
{
	if (m_cards.size() < 2)
	{
		std::cout << "Not enough cards to shuffle.\n";
		return;
	}

	std::random_device rd;
	std::mt19937 gen(rd());

	std::shuffle(m_cards.begin(), m_cards.end(), gen);
}

CardPile::~CardPile()
{
	std::cout << "CardPile destroyed.\n";
}

std::weak_ptr<BaseCard> CardPile::FindFirstCard(std::string_view name) const
{
	auto res = std::ranges::find_if(
		m_cards,
		[name](const std::weak_ptr<BaseCard>& weakCard)
		{
			auto card = weakCard.lock();

			if (!card)
			{
				return false;
			}

			return card->GetName() == name;
		}
	);

	if (res == m_cards.end())
	{
		return {};
	}
	
	return *res;
}

std::weak_ptr<BaseCard> CardPile::FindFirstCard(cards::BaseCard::CardType cardType) const
{
	auto res = std::ranges::find_if(
		m_cards,
		[cardType](const std::weak_ptr<BaseCard>& weakCard)
		{
			auto card = weakCard.lock();

			if (!card)
			{
				return false;
			}

			return card->GetCardType() == cardType;
		}
	);

	if (res == m_cards.end())
	{
		return {};
	}

	return *res;
}

[[nodiscard]] std::weak_ptr<BaseCard> CardPile::FindFirstCard(CardSearchCriteria criteria) const
{
	auto res = std::ranges::find_if(
		m_cards,
		[&criteria](const std::weak_ptr<BaseCard>& weakCard)
		{
			auto card = weakCard.lock();

			if (!card)
			{
				return false;
			}

			return std::visit(
				Overloaded
				{
					[&card](std::string_view name)
					{
						return card->GetName() == name;
					},
					[&card](BaseCard::CardType cardType)
					{
						return card->GetCardType() == cardType;
					}
				},
				criteria
			);
		}
	);

	if (res == m_cards.end())
	{
		return {};
	}

	return *res;
}

} // namespace cards