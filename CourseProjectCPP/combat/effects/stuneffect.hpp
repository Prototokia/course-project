#pragma once

#include "combat/baseeffect.hpp"

namespace combat
{

class StunEffect final : public BaseEffect
{
public:
    StunEffect(DurationType durationType, int remainingTurns);

    void Apply(EffectContext& context) override;
};

} 
