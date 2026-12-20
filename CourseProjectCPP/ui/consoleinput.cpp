#include "ui/consoleinput.hpp"

#include <charconv>
#include <string>
#include <string_view>
#include <system_error>
#include <istream>

namespace ui
{

const char* QuitRequested::what() const noexcept
{
    return "User requested to quit the game.";
}

bool ConsoleInput::ReadInteger(std::istream& input, int& value)
{
    std::string line;

    if (!std::getline(input, line))
    {
        if (input.eof())
        {
            throw QuitRequested{};
        }

        return false;
    }

    const std::size_t first = line.find_first_not_of(" \t\r\n");

    if (first == std::string::npos)
    {
        if (input.eof())
        {
            throw QuitRequested{};
        }

        return false;
    }

    const std::size_t last = line.find_last_not_of(" \t\r\n");
    const std::string_view token{ line.data() + first, last - first + 1 };

    if (token == "q" || token == "Q")
    {
        throw QuitRequested{};
    }

    const char* begin = token.data();
    const char* end = token.data() + token.size();

    if (*begin == '+')
    {
        ++begin;

        if (begin == end || *begin == '-')
        {
            if (input.eof())
            {
                throw QuitRequested{};
            }

            return false;
        }
    }

    int parsedValue{};

    const auto [parsedEnd, error] = std::from_chars(begin, end, parsedValue);

    if (error != std::errc{} || parsedEnd != end)
    {
        if (input.eof())
        {
            throw QuitRequested{};
        }

        return false;
    }

    value = parsedValue;
    return true;
}

}