#pragma once
#include "combat/itarget.hpp"
#include "entities/enemy.hpp"

#include <string>

namespace combat
{

class IIntent
{
public:
	virtual ~IIntent() noexcept = default;

	virtual void Execute(entities::Enemy& enemy, combat::ITarget& target) = 0;

	[[nodiscard]] virtual std::string GetDescription() const = 0;
};

}