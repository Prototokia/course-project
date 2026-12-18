#pragma once

#include "combat/iintent.hpp"

namespace combat
{

class BlockIntent final : public IIntent
{
private:
    int m_blockAmount;

public:
    explicit BlockIntent(int blockAmount);

    void Execute(entities::Enemy& enemy, ITarget& target) override;
};

}
