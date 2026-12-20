#pragma once
#include "combat/effectcontext.hpp"

#include <string>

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
	std::string_view m_name;
	DurationType m_durationType;
	int m_remainingTurns{0};

public:
	explicit BaseEffect(std::string_view name, DurationType durationType, int remainingTurns);

	virtual ~BaseEffect() noexcept = default;

	virtual void Apply(EffectContext& context) = 0;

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

	[[nodiscard]]
	virtual std::string Describe() const;
};

}