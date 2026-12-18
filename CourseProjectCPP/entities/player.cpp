#include "player.hpp"
#include "policies/standardhealingpolicy.hpp"
#include "exceptions/gameruleexceptions.hpp"

namespace entities
{

Player::Player(std::int32_t health, std::int32_t mana, std::int32_t coins)
	: m_maxHealth{ health }
	, m_maxMana{ mana }
	, m_coins{ coins }
	, m_currentHealth{ health }
	, m_currentMana{ mana }
	, m_healingPolicy{std::make_unique<StandardHealingPolicy>()}
{}


void Player::TakeDamage(std::int32_t damageAmount)
{
	if (damageAmount < 0)
	{
		throw game::InvalidAmount{ "Damage", damageAmount };
	}
	if (m_currentHealth - damageAmount < 0)
	{
		m_currentHealth = 0;
	}
	else
	{
		m_currentHealth -= damageAmount;
	}
}

void Player::Heal(std::int32_t healAmount)
{
	if (healAmount < 0)
	{
		throw game::InvalidAmount{ "Healing", healAmount };
	}
	
	if (m_healingFunction)
	{
		m_currentHealth = m_healingFunction(m_currentHealth, m_maxHealth, healAmount);
	}
	else
	{
		m_currentHealth = m_healingPolicy->CalculateNewHealth(m_currentHealth, m_maxHealth, healAmount);
	}
}

bool Player::DrawCard()
{
	while (true)
	{
		if (m_draw.GetCount() == 0)
		{
			if (m_discard.GetCount() == 0)
			{
				std::cout << "Both draw and discard piles are empty! Cannot draw.\n";

				return false;
			}

			while (m_discard.GetCount() > 0)
			{
				auto recycledCard = m_discard.DrawCard();

				if (recycledCard.expired())
				{
					std::cout << "Skipping expired card reference.\n";
					continue;
				}

				m_draw.AddCard(std::move(recycledCard));
			}

			m_draw.Shuffle();
		}

		auto drawnCard = m_draw.DrawCard();

		if (drawnCard.expired())
		{
			std::cout << "Skipping expired card reference.\n";
			continue;
		}

		if (m_hand.GetCount() >= MAX_HAND_SIZE)
		{
			std::cout << "Hand is full.\n";

			m_discard.AddCard(std::move(drawnCard));
		}
		else
		{
			m_hand.AddCard(std::move(drawnCard));
		}

		return true;
	}
}

bool Player::PlayCard(std::int32_t cardIndex)
{
	if (cardIndex < 0 || cardIndex >= m_hand.GetCount())
	{
		std::cout << "Invalid card index.\n";

		return false;
	}

	auto cardToPlay = m_hand.GetCardAt(cardIndex).lock();

	if (!cardToPlay)
	{
		m_hand.RemoveCardAt(cardIndex);

		return false;
	}
	if (!cardToPlay->Play(*this))
	{
		return false;
	}

	auto played = m_hand.RemoveCardAt(cardIndex);
	m_discard.AddCard(std::move(played));

	return true;
}

void Player::AddCardToDeck(const std::shared_ptr<cards::BaseCard>& card)
{
	if (!card)
	{
		return;
	}

	m_deck.AddCard(std::weak_ptr<cards::BaseCard>{ card });;
}

void Player::PrepareForCombat()
{
	for (std::int32_t i = 0; i < m_deck.GetCount(); i++) 
	{
		auto card = m_deck.GetCardAt(i).lock();

		if (!card) 
		{
			continue;
		}

		m_draw.AddCard(std::weak_ptr<cards::BaseCard>{ card });
	}
}

[[nodiscard]] std::array<std::size_t, 3> Player::GetDeckStatistics() const
{
	std::array<std::size_t, 3> statistics{};

	std::ranges::for_each(
		m_deck.GetCards(),
		[&statistics](const std::weak_ptr<cards::BaseCard>& weakCard)
		{
			auto card = weakCard.lock();

			if (!card)
			{
				return;
			}

			auto index = cards::GetCardTypeIndex(card->GetCardType());

			if (!index)
			{
				return;
			}

			++statistics[*index];
		}
	);

	return statistics;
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

void Player::ApplyEffects()
{
	std::ranges::for_each(
		m_effects,
		[this](const auto& effect)
		{
			effect->Apply(*this);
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

Player::~Player() noexcept
{
	std::cout << "Player destroyed.\n";
}

} // namespace entities