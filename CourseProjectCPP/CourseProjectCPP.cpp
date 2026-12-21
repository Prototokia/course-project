// CourseProjectCPP.cpp: определяет точку входа для приложения.

#include "gamesession.hpp"
#include "ui/mainmenu.hpp"
#include "utils/consolecolor.hpp"

int main()
{
    utils::console::EnableVirtualTerminalProcessing();

    ui::MainMenu mainMenu;

    if (mainMenu.Run() == ui::MainMenu::Choice::eNewGame)
    {
        game::GameSession session;

        session.StartNewGame();
        session.Run();
    }

    return 0;
}