#pragma once

namespace ui
{

class MainMenu final
{
public:
    enum class Choice
    {
        eNewGame,
        eExit
    };

    [[nodiscard]]
    Choice Run() const;
};

}
