#pragma once
#include "combat/effecttrigger.hpp"

namespace combat
{

class IEffectReceiver;

class BaseEffect
{
public:
	enum class DurationType
	{
		eTurns,
		eUntilCombatEnd
	};

private:
	DurationType m_durationType;
	int m_remainingTurns{0};

public:
	explicit BaseEffect(DurationType durationType, int remainingTurns);

	virtual ~BaseEffect() noexcept = default;

	virtual void Apply(IEffectReceiver& target, combat::EffectTrigger trigger) = 0;

	[[nodiscard]]
	bool IsExpired(bool isCombatEnd) const noexcept;

	void AdvanceTurn() noexcept;

	[[nodiscard]]
	DurationType GetDurationType() const noexcept
	{
		return m_durationType;
	}

	[[nodiscard]]
	int GetRemainingTurns() const noexcept
	{
		return m_remainingTurns;
	}
};

}