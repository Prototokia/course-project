#pragma once
#include "itarget.hpp"

namespace combat
{

class IDamageDealer
{
public:
    virtual ~IDamageDealer() noexcept = default;

    virtual void DealDamage(IEffectReceiver& source, ITarget& target, int amount) const = 0;
};

}

