// CourseProjectCPP.cpp: определяет точку входа для приложения.

#include "CourseProjectCPP.h"

#include <iostream>
#include <memory>
#include <span>
#include <vector>
#include <cstddef>
#include <utility>
#include <unordered_set>

int main()
{
    utils::console::EnableVirtualTerminalProcessing();

    game::GameSession session;

    session.StartNewGame();
    session.Run();

    return 0;
}