#pragma once

#include "combat/iintent.hpp"

namespace combat
{

class BlockIntent final : public IIntent
{
private:
    int m_block;

public:
    explicit BlockIntent(int block);

    void Execute(entities::Enemy& enemy, ITarget& target) override;
};

}
