#pragma once

#include "basecard.hpp"

#include <memory>
#include <string_view>

namespace cards
{

class CardFactory final
{
public:
    CardFactory() = delete;

    [[nodiscard]]
    static std::unique_ptr<BaseCard> Create(std::string_view cardId);
};

}
