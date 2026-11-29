#pragma once

#include "combat/itarget.hpp"

namespace combat
{

class IEffect
{

public:
	virtual ~IEffect() noexcept = default;

	virtual void Apply(ITarget& target) = 0;

	[[nodiscard]] virtual bool IsExpired() const = 0;
};

}