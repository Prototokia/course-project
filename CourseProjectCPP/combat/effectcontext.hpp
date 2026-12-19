#pragma once

#include "combat/effecttrigger.hpp"

namespace combat
{

class IEffectReceiver;

struct EffectContext
{
    EffectTrigger trigger;
    IEffectReceiver& receiver;

    int amount{ 0 };
    bool canAct{ true };
};

}

