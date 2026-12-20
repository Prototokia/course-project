#include "ui/mainmenu.hpp"

#include "ui/consoleinput.hpp"
#include "utils/consolecolor.hpp"

#include <iostream>
#include <string>

namespace ui
{

MainMenu::Choice MainMenu::Run() const
{
    std::string statusMessage;

    while (true)
    {
        utils::console::Clear();

        const std::string border(78, '=');

        std::cout << utils::console::CYAN << border << '\n';

        std::cout << utils::console::BOLD << utils::console::MAGENTA
            << "\n                         THAUMATURGE\n"
            << utils::console::RESET;

        std::cout << utils::console::CYAN
            << "                    A DECKBUILDING ROGUELIKE\n\n"
            << border << '\n'
            << utils::console::RESET;

        std::cout << utils::console::BOLD << utils::console::GREEN
            << "\n                         [1] NEW GAME\n"
            << utils::console::RESET;

        std::cout << utils::console::BOLD << utils::console::RED
            << "\n                         [0] EXIT\n"
            << utils::console::RESET;

        std::cout << "\n" << utils::console::GRAY
            << "             Press Q at any input prompt to quit.\n"
            << utils::console::RESET;

        if (!statusMessage.empty())
        {
            std::cout << '\n' << utils::console::YELLOW
                << statusMessage << utils::console::RESET << '\n';

            statusMessage.clear();
        }

        std::cout << "\nChoose an option: ";

        int choice{};

        try
        {
            if (!ConsoleInput::ReadInteger(std::cin, choice))
            {
                statusMessage = "Invalid input.";
                continue;
            }
        }
        catch (const QuitRequested&)
        {
            return Choice::eExit;
        }

        switch (choice)
        {
        case 1:
            return Choice::eNewGame;

        case 0:
            return Choice::eExit;

        default:
            statusMessage = "Invalid menu selection.";
            break;
        }
    }
}

}