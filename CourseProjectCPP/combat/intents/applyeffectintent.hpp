#pragma once

#include "combat/iintent.hpp"
#include "combat/baseeffect.hpp"

#include <functional>
#include <memory>

namespace combat
{

class ApplyEffectIntent final : public IIntent
{
private:
    std::function<std::unique_ptr<BaseEffect>()> m_effectFactory;

public:
    explicit ApplyEffectIntent(std::function<std::unique_ptr<BaseEffect>()> effectFactory);

    void Execute(entities::Enemy& enemy, combat::ITarget& target) override;
};

}