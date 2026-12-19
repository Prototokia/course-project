#pragma once

#include "combat/baseeffect.hpp"
#include "combat/effectcontext.hpp"

#include <memory>

namespace combat
{

class IEffectReceiver
{
public:

	virtual ~IEffectReceiver() noexcept = default;

	virtual void AddEffect(std::unique_ptr<BaseEffect> effect) = 0;

	virtual void ApplyEffects(EffectContext& context) = 0;

	virtual void RemoveExpiredEffects(bool isCombatEnd = false) = 0;
};

}