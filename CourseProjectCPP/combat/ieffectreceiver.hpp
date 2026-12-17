#pragma once

#include "combat/ieffect.hpp"

#include <memory>

namespace combat
{

class IEffectReceiver
{
public:
	virtual ~IEffectReceiver() noexcept = default;

	virtual void AddEffect(std::unique_ptr<IEffect> effect) = 0;

	virtual void ApplyEffects() = 0;

	virtual void RemoveExpiredEffects() = 0;
};

}