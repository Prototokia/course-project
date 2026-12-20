#pragma once

#include <istream>
#include <limits>

namespace utils
{

inline bool ReadInteger(std::istream& input, int& value)
{
    if (input >> value)
    {
        return true;
    }

    if (!input.eof())
    {
        input.clear();
        input.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    return false;
}

}