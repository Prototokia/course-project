#pragma once

#include <iostream>
#include <string_view>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace utils::console
{

    inline constexpr std::string_view RESET = "\033[0m";

    inline constexpr std::string_view RED = "\033[31m";
    inline constexpr std::string_view GREEN = "\033[32m";
    inline constexpr std::string_view YELLOW = "\033[33m";
    inline constexpr std::string_view BLUE = "\033[34m";
    inline constexpr std::string_view MAGENTA = "\033[35m";
    inline constexpr std::string_view CYAN = "\033[36m";
    inline constexpr std::string_view WHITE = "\033[37m";
    inline constexpr std::string_view GRAY = "\033[90m";

    inline constexpr std::string_view BOLD = "\033[1m";

    inline void EnableVirtualTerminalProcessing() noexcept
    {
#ifdef _WIN32
        const HANDLE outputHandle = GetStdHandle(STD_OUTPUT_HANDLE);

        if (outputHandle == INVALID_HANDLE_VALUE || outputHandle == nullptr)
        {
            return;
        }

        DWORD consoleMode{};

        if (GetConsoleMode(outputHandle, &consoleMode))
        {
            SetConsoleMode(outputHandle, consoleMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
        }
#endif
    }

    inline void Clear()
    {
        std::cout << "\033[2J\033[H" << std::flush;
    }

}
