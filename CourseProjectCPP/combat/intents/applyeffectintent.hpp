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
    std::string m_description;

public:
    explicit ApplyEffectIntent(std::string description, std::function<std::unique_ptr<BaseEffect>()> effectFactory);

    void Execute(entities::Enemy& enemy, combat::ITarget& target) override;

    [[nodiscard]] std::string GetDescription() const override;
};

}