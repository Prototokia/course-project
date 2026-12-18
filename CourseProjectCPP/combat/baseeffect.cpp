#include "baseeffect.hpp"

#include <stdexcept>

namespace combat
{

BaseEffect::BaseEffect(DurationType durationType, int remainingTurns)
	: m_durationType{ durationType }
	, m_remainingTurns{ remainingTurns }
{
	if (remainingTurns < 0)
	{
		throw std::invalid_argument("Effect duration cannot be negative");
	}

	switch (durationType)
	{
		case DurationType::Turns:
		{
			if (m_remainingTurns <= 0)
			{
				throw new std::invalid_argument("Turn-based effect must have positive duration");
			}
			break;
		}
		case DurationType::UntilCombatEnd:
			m_remainingTurns = 0;
			break;
		default:
			throw new std::invalid_argument("Unknown duration type");
	}
}

bool BaseEffect::IsExpired(bool isCombatEnd) const noexcept
{
	if (isCombatEnd)
	{
		return true;
	}

	return m_durationType == DurationType::Turns && m_remainingTurns == 0;
}

void BaseEffect::AdvanceTurn() noexcept
{
	if (m_durationType == DurationType::Turns && m_remainingTurns > 0)
	{
		m_remainingTurns--;
	}
}

}