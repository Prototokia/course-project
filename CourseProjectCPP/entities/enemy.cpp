#include "entities/enemy.hpp"
#include "combat/iintent.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <utility>

namespace entities
{

Enemy::Enemy(std::string_view name, int health)
    : m_name { name }
	, m_maxHealth{ health }
    , m_currentHealth{ health }
{
	if (m_name.empty())
	{
		throw std::invalid_argument("Enemy name cannot be empty.");
	}

    if (health <= 0)
    {
        throw std::invalid_argument("Maximum health must be positive.");
    }
}

void Enemy::TakeDamage(int damageAmount)
{
	if (damageAmount < 0)
	{
		throw std::invalid_argument("Damage amount cannot be negative.");
	}

	const int absorbedDamage = std::min(m_block, damageAmount);

	m_block -= absorbedDamage;

	const int remainingDamage = damageAmount - absorbedDamage;

	m_currentHealth = std::max(0, m_currentHealth - remainingDamage);
}

void Enemy::Heal(int healAmount)
{
	if (healAmount < 0)
	{
		throw std::invalid_argument("Heal amount cannot be negative.");
	}

	const int availableHealth = m_maxHealth - m_currentHealth;

	m_currentHealth += std::min(healAmount, availableHealth);
}

void Enemy::GainBlock(int blockAmount)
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

void Enemy::ResetBlock() noexcept
{
	m_block = 0;
}

void Enemy::AddIntent(std::unique_ptr<combat::IIntent> intent)
{
	if (!intent)
	{
		return;
	}

	m_intents.push_back(std::move(intent));
}

void Enemy::AdvanceIntent() noexcept
{
	if (m_intents.empty())
	{
		return;
	}

	m_currentIntentIndex = (m_currentIntentIndex + 1) % m_intents.size();
}

void Enemy::PerformTurn(combat::ITarget& target)
{
	if (m_currentHealth <= 0)
	{
		return;
	}

	auto* currentIntent = GetCurrentIntent();

	if (!currentIntent)
	{
		return;
	}

	currentIntent->Execute(*this, target);

	AdvanceIntent();
}

void Enemy::AddEffect(std::unique_ptr<combat::BaseEffect> effect)
{
	if (!effect)
	{
		return;
	}

	m_effects.push_front(std::move(effect));
}

void Enemy::ApplyEffects(combat::EffectContext& context)
{
	std::ranges::for_each(
		m_effects,
		[&context](const auto& effect)
		{
			effect->Apply(context);
		}
	);
}

void Enemy::RemoveExpiredEffects(bool isCombatEnd)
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

Enemy::~Enemy() noexcept = default;


[[nodiscard]] std::vector<const combat::BaseEffect*> Enemy::GetEffects() const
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
}