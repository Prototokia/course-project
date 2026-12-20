#pragma once

#include <exception>
#include <iosfwd>

namespace ui
{

class QuitRequested final : public std::exception
{
public:
    const char* what() const noexcept override;
};

class ConsoleInput final
{
public:
    [[nodiscard]]
    static bool ReadInteger(std::istream& input, int& value);
};

}
