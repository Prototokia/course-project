#pragma once

#include "basecard.hpp"
#include "entities/player.hpp"
#include "combat/itarget.hpp"
#include "combat/damagedealer.hpp"

#include <string>

namespace cards
{

class FireballCard final : public BaseCard, public combat::DamageDealer
{
private:
	static constexpr auto MANA_COST = 2;
	static constexpr auto VALUE = 12;
	static constexpr auto UPGRADE_BONUS = 5;
	static constexpr auto NAME = "Fireball";
	inline static const std::string DESCRIPTION = std::string{ "Deals " } + std::to_string(VALUE) + " damage";


	bool ApplyEffect(entities::Player& player, std::span<combat::ITarget* const> targets) override;
	bool ApplyUpgrade() override;

public:
	FireballCard();

	std::unique_ptr<BaseCard> Clone() const override;
	std::string Describe() const override;

	[[nodiscard]]
	bool RequiresTargetSelection() const noexcept override
	{
		return true;
	}
};

}