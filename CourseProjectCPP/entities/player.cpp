#include "player.hpp"
#include "policies/standardhealingpolicy.hpp"
#include "exceptions/gameruleexceptions.hpp"

namespace entities
{

Player::Player(int health, int mana, int coins)
	: m_maxHealth{ health }
	, m_currentHealth{ health }
	, m_maxMana{ mana }
	, m_currentMana{ mana }
	, m_coins{ coins }
{
	if (health <= 0)
	{
		throw std::invalid_argument("Maximum health must be positive.");
	}

	if (mana < 0)
	{
		throw std::invalid_argument("Mana cannot be negative.");
	}

	if (coins < 0)
	{
		throw std::invalid_argument("Coins cannot be negative.");
	}
}

void Player::TakeDamage(int damageAmount)
{
	if (damageAmount < 0)
	{
		throw std::invalid_argument("Damage amount cannot be negative.");
	}

	const int absorbedDamage = std::min(m_block, damageAmount);

	m_block -= absorbedDamage;

	const int remainingDamage = damageAmount - absorbedDamage;

	m_currentHealth = std::max(0,m_currentHealth - remainingDamage);
}

void Player::Heal(int healAmount)
{
	if (healAmount < 0)
	{
		throw std::invalid_argument("Heal amount cannot be negative.");
	}
	
	const int availableHealth = m_maxHealth - m_currentHealth;

	m_currentHealth += std::min(healAmount, availableHealth);
}

void Player::GainMana(int manaAmount)
{
	if (manaAmount < 0)
	{
		throw std::invalid_argument("Mana amount cannot be negative.");
	}

	if (manaAmount > std::numeric_limits<int>::max() - m_currentMana)
	{
		throw std::overflow_error("Mana overflow.");
	}

	m_currentMana += manaAmount;
}

bool Player::TrySpendMana(int manaAmount)
{
	if (manaAmount < 0)
	{
		throw std::invalid_argument("Mana amount cannot be negative.");
	}

	if (manaAmount > m_currentMana)
	{
		return false;
	}

	m_currentMana -= manaAmount;

	return true;
}

void Player::GainCoins(int coinsAmount)
{
	if (coinsAmount < 0)
	{
		throw std::invalid_argument("Coins amount cannot be negative.");
	}

	if (coinsAmount > std::numeric_limits<int>::max() - m_coins)
	{
		throw std::overflow_error("Coins overflow.");
	}

	m_coins += coinsAmount;
}

bool Player::TrySpendCoins(int coinsAmount)
{
	if (coinsAmount < 0)
	{
		throw std::invalid_argument("Coins amount cannot be negative.");
	}

	if (coinsAmount > m_coins)
	{
		return false;
	}

	m_coins -= coinsAmount;

	return true;
}

void Player::GainBlock(int blockAmount)
{
	if (blockAmount < 0)
	{
		throw std::invalid_argument("Block amount cannot be negative.");
	}

	if (blockAmount > std::numeric_limits<int>::max() - m_block)
	{
		throw std::overflow_error("Block overflow.");
	}

	m_block += blockAmount;
}

void Player::ResetBlock() noexcept
{
	m_block = 0;
}

bool Player::DrawCard()
{
	if (m_draw.GetCount() == 0)
	{
		if (m_discard.GetCount() == 0)
		{
			return false;
		}

		while (m_discard.GetCount() > 0)
		{
			auto recycledCard = m_discard.DrawCard();
			auto card = recycledCard.lock();

			if (!card)
			{
				continue;
			}

			if (card->GetCardType() == cards::BaseCard::CardType::eTalent && card->HasBeenPlayedThisCombat())
			{
				continue;
			}

			m_draw.AddCard(std::move(recycledCard));
		}

		if (m_draw.GetCount() == 0)
		{
			return false;
		}

		m_draw.Shuffle();
	}

	auto drawnCard = m_draw.DrawCard();

	if (drawnCard.expired())
	{
		return false;
	}

	if (m_hand.GetCount() >= MAX_HAND_SIZE)
	{
		m_discard.AddCard(std::move(drawnCard));
	}
	else
	{
		m_hand.AddCard(std::move(drawnCard));
	}

	return true;
}

bool Player::PlayCard(int cardIndex, std::span<combat::ITarget* const> targets)
{
	if (cardIndex < 0 || cardIndex >= m_hand.GetCount())
	{
		return false;
	}

	auto cardToPlay = m_hand.GetCardAt(cardIndex).lock();

	if (!cardToPlay)
	{
		m_hand.RemoveCardAt(cardIndex);

		return false;
	}
	if (!cardToPlay->Play(*this, targets))
	{
		return false;
	}

	auto playedCard = m_hand.RemoveCardAt(cardIndex);

	m_discard.AddCard(std::move(playedCard));

	return true;
}

void Player::StartTurn(int cardsToDraw)
{
	if (cardsToDraw < 0)
	{
		throw std::invalid_argument("Number of cards to draw cannot be negative.");
	}

	m_currentMana = m_maxMana;

	ResetBlock();

	for (int i = 0; i < cardsToDraw; i++)
	{
		if (!DrawCard())
		{
			break;
		}
	}
}

void Player::EndTurn()
{
	while (m_hand.GetCount() > 0)
	{
		auto card = m_hand.DrawCard();

		if (!card.expired())
		{
			m_discard.AddCard(std::move(card));
		}
	}

	m_currentMana = 0;
}
void Player::AddCardToDeck(const std::shared_ptr<cards::BaseCard>& card)
{
	if (!card)
	{
		return;
	}

	const auto alreadyOwned = std::ranges::find(m_ownedCards, card);

	if (alreadyOwned != m_ownedCards.end())
	{
		return;
	}

	m_ownedCards.push_back(card);

	m_deck.AddCard(std::weak_ptr<cards::BaseCard>{ card });
}

bool Player::RemoveCardFromDeck(int cardIndex)
{
	auto card = m_deck.GetCardAt(cardIndex).lock();

	if (!card)
	{
		return false;
	}

	const auto ownedCard = std::ranges::find(m_ownedCards, card);

	if (ownedCard == m_ownedCards.end())
	{
		return false;
	}

	m_deck.RemoveCardAt(cardIndex);

	m_ownedCards.erase(ownedCard);

	return true;
}

void Player::PrepareForCombat()
{
	m_hand.Clear();
	m_discard.Clear();
	m_draw.Clear();

	for (const auto& card : m_ownedCards)
	{
		if (card)
		{
			card->ResetCombatUsage();
		}
	}

	for (const auto& weakCard : m_deck.GetCards())
	{
		m_draw.AddCard(weakCard);
	}

	m_draw.Shuffle();
}

[[nodiscard]] std::map<std::string, std::size_t> Player::GetDeckComposition() const
{
	std::map<std::string, std::size_t> composition{};

	std::ranges::for_each(
		m_deck.GetCards(),
		[&composition](const std::weak_ptr<cards::BaseCard>& weakCard)
		{
			auto card = weakCard.lock();

			if (!card)
			{
				return;
			}

			auto cardName = card->GetName();

			composition[std::string{ cardName }]++;
		}
	);

	return composition;
}

void Player::AddEffect(std::unique_ptr<combat::BaseEffect> effect)
{
	if (!effect)
	{
		return;
	}

	m_effects.push_front(std::move(effect));
}

void Player::ApplyEffects(combat::EffectContext& context)
{
	std::ranges::for_each(
		m_effects,
		[&context](const auto& effect)
		{
			effect->Apply(context);
		}
	);
}

void Player::RemoveExpiredEffects(bool isCombatEnd)
{
	if (!isCombatEnd)
	{
		std::ranges::for_each(
			m_effects,
			[](auto& effect)
			{
				if (effect)
				{
					effect->AdvanceTurn();
				}
			}
		);
	}

	std::erase_if(
		m_effects,
		[isCombatEnd](const auto& effect)
		{
			return !effect || effect->IsExpired(isCombatEnd);
		}
	);
}

[[nodiscard]] std::vector<const combat::BaseEffect*> Player::GetEffects() const
{
	std::vector<const combat::BaseEffect*> effects;
	effects.reserve(m_effects.size());

	for (const auto& effect : m_effects)
	{
		if (effect)
		{
			effects.push_back(effect.get());
		}
	}

	return effects;
}

} // namespace entities