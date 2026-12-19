#pragma once

#include "combat/iintent.hpp"

namespace combat
{

class AttackIntent final : public IIntent
{

private:
	int m_damage;

public:
	explicit AttackIntent(int damage);

	~AttackIntent() noexcept override = default;

	void Execute(entities::Enemy& enemy, combat::ITarget& target) override;

	[[nodiscard]] std::string GetDescription() const override;
};

}