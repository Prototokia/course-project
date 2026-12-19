#pragma once

namespace combat
{
class IEffectReceiver;
class ITarget;

class DamageDealer
{
public:
    void DealDamage(
        IEffectReceiver& source,
        ITarget& target,
        int amount
    ) const;
};

}

