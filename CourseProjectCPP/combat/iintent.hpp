#pragma once
#include "combat/itarget.hpp"
#include "entities/enemy.hpp"

namespace combat
{

class IIntent
{
public:
	virtual ~IIntent() noexcept = default;

	virtual void Execute(entities::Enemy& enemy, combat::ITarget& target) = 0;
};

}