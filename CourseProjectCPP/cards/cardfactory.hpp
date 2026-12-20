#pragma once

#include "basecard.hpp"

#include <memory>
#include <string_view>
#include <vector>
#include <cstddef>

namespace cards
{

class CardFactory final
{
public:
    CardFactory() = delete;

    [[nodiscard]]
    static std::unique_ptr<BaseCard> Create(std::string_view cardId);

    [[nodiscard]]
    static std::vector<std::unique_ptr<BaseCard>> CreateRandomSelection(std::size_t count);
};

}
