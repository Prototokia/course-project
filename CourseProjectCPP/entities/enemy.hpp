#pragma once

#include "combat/itarget.hpp"
#include "combat/ieffectreceiver.hpp"
#include "combat/baseeffect.hpp"
#include "combat/damagedealer.hpp"

#include <cstddef>
#include <list>
#include <memory>
#include <vector>
#include <algorithm>
#include <limits>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>

namespace combat
{
	class IIntent;
}

namespace entities
{

class Enemy : public combat::ITarget, public combat::IEffectReceiver, public combat::DamageDealer
{
private:
	static constexpr int BASE_BLOCK = 0;
	static constexpr int BASE_HEALTH = 0;

	std::string m_name;
	int m_maxHealth{ BASE_HEALTH };
	int m_currentHealth{ BASE_HEALTH };
	int m_block{ BASE_BLOCK };

	std::vector<std::unique_ptr<combat::IIntent>> m_intents;
	std::size_t m_currentIntentIndex{ 0 };

	std::list<std::unique_ptr<combat::BaseEffect>> m_effects;

public:
	explicit Enemy(std::string_view name,int health);

	Enemy() = delete;
	Enemy(const Enemy&) = delete;
	Enemy(Enemy&&) = delete;
	Enemy& operator=(const Enemy&) = delete;
	Enemy& operator=(Enemy&&) = delete;

	~Enemy() noexcept override;

	void TakeDamage(int damageAmount) override;
	void Heal(int healAmount);
	void GainBlock(int blockAmount);
	void ResetBlock() noexcept;

	void AddIntent(std::unique_ptr<combat::IIntent> intent);
	void PerformTurn(combat::ITarget& target);
	void AdvanceIntent() noexcept;

	void AddEffect(std::unique_ptr<combat::BaseEffect> effect) override;
	void ApplyEffects(combat::EffectContext& context) override;
	void RemoveExpiredEffects(bool isCombatEnd = false) override;

	[[nodiscard]]
	std::vector<const combat::BaseEffect*> GetEffects() const override;

	[[nodiscard]] combat::IIntent* GetCurrentIntent() noexcept
	{
		if (m_intents.empty())
		{
			return nullptr;
		}

		return m_intents[m_currentIntentIndex].get();
	}

	[[nodiscard]] const combat::IIntent* GetCurrentIntent() const noexcept
	{
		if (m_intents.empty())
		{
			return nullptr;
		}

		return m_intents[m_currentIntentIndex].get();
	}

	[[nodiscard]] std::string_view GetName() const noexcept
	{
		return m_name;
	}

	[[nodiscard]] int GetMaxHealth() const noexcept
	{
		return m_maxHealth;
	}

	[[nodiscard]] int GetCurrentHealth() const noexcept
	{
		return m_currentHealth;
	}

	[[nodiscard]] int GetBlock() const noexcept
	{
		return m_block;
	}
};

}