#include "ui/dungeonview.hpp"

#include "dungeon/rooms/combatroom.hpp"
#include "dungeon/rooms/eventroom.hpp"
#include "dungeon/rooms/restroom.hpp"
#include "dungeon/rooms/shop/shoproom.hpp"
#include "utils/consolecolor.hpp"

#include <algorithm>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

namespace ui
{

void DungeonView::RenderAvailableRooms(const entities::Player& player, const std::vector<dungeon::BaseRoom*>& availableRooms, const dungeon::BaseRoom* finalRoom, std::string_view statusMessage) const
{
    utils::console::Clear();

    const std::string border(78, '=');

    std::cout << utils::console::CYAN << border << '\n'
        << utils::console::RESET;

    std::cout << utils::console::BOLD << utils::console::MAGENTA
        << "\n                         THE DUNGEON\n"
        << utils::console::RESET;

    std::cout << utils::console::CYAN
        << "                       CHOOSE YOUR PATH\n\n"
        << border << '\n'
        << utils::console::RESET;

    const int health = player.GetCurrentHealth();
    const int maxHealth = player.GetMaxHealth();

    const auto healthColor = health <= maxHealth / 4
        ? utils::console::RED
        : health <= maxHealth / 2
        ? utils::console::YELLOW
        : utils::console::GREEN;

    std::cout << utils::console::BOLD << "PLAYER  " << utils::console::RESET
        << "HP: " << healthColor << health << '/' << maxHealth
        << utils::console::RESET
        << "  |  COINS: " << utils::console::YELLOW
        << player.GetCoins() << utils::console::RESET
        << "  |  DECK: " << player.GetDeckCardCount() << " cards\n\n";

    std::cout << utils::console::BOLD << utils::console::CYAN
        << "AVAILABLE ROOMS" << utils::console::RESET << "\n\n";

    std::vector<std::vector<std::string>> panels;
    std::vector<std::string_view> panelColors;

    panels.reserve(availableRooms.size());
    panelColors.reserve(availableRooms.size());

    for (std::size_t i = 0; i < availableRooms.size(); ++i)
    {
        const auto* room = availableRooms[i];

        if (!room)
        {
            continue;
        }

        std::string_view roomName;
        std::string_view description;
        std::string_view color;

        if (room == finalRoom)
        {
            roomName = "FINAL BOSS";
            description = "Face the final challenge.";
            color = utils::console::RED;
        }
        else if (dynamic_cast<const dungeon::CombatRoom*>(room))
        {
            roomName = "COMBAT";
            description = "Defeat enemies and earn rewards.";
            color = utils::console::RED;
        }
        else if (dynamic_cast<const dungeon::EventRoom*>(room))
        {
            roomName = "EVENT";
            description = "An unexpected encounter awaits.";
            color = utils::console::MAGENTA;
        }
        else if (dynamic_cast<const dungeon::ShopRoom*>(room))
        {
            roomName = "SHOP";
            description = "Buy cards or remove one.";
            color = utils::console::YELLOW;
        }
        else if (dynamic_cast<const dungeon::RestRoom*>(room))
        {
            roomName = "REST";
            description = "Recover HP or upgrade a card.";
            color = utils::console::GREEN;
        }
        else
        {
            roomName = "UNKNOWN";
            description = "Unknown room.";
            color = utils::console::GRAY;
        }

        panels.push_back({
            '[' + std::to_string(i + 1) + "] " + std::string{ roomName },
            std::string{ description }
            });

        panelColors.push_back(color);
    }

    for (std::size_t i = 0; i < panels.size(); i += 2)
    {
        const bool hasRightPanel = i + 1 < panels.size();
        const std::string panelBorder(PANEL_WIDTH - 2, '-');

        std::cout << '+' << panelBorder << '+';

        if (hasRightPanel)
        {
            std::cout << "  +" << panelBorder << '+';
        }

        std::cout << '\n';

        const std::size_t rowCount = hasRightPanel
            ? std::max(panels[i].size(), panels[i + 1].size())
            : panels[i].size();

        for (std::size_t row = 0; row < rowCount; ++row)
        {
            std::cout << "| ";

            if (row < panels[i].size())
            {
                if (row == 0)
                {
                    std::cout << utils::console::BOLD << panelColors[i];
                }

                std::cout << panels[i][row];

                if (row == 0)
                {
                    std::cout << utils::console::RESET;
                }

                std::cout << std::string(
                    PANEL_CONTENT_WIDTH - panels[i][row].size(), ' ');
            }
            else
            {
                std::cout << std::string(PANEL_CONTENT_WIDTH, ' ');
            }

            std::cout << " |";

            if (hasRightPanel)
            {
                std::cout << "  | ";

                if (row < panels[i + 1].size())
                {
                    if (row == 0)
                    {
                        std::cout << utils::console::BOLD << panelColors[i + 1];
                    }

                    std::cout << panels[i + 1][row];

                    if (row == 0)
                    {
                        std::cout << utils::console::RESET;
                    }

                    std::cout << std::string(
                        PANEL_CONTENT_WIDTH - panels[i + 1][row].size(), ' ');
                }
                else
                {
                    std::cout << std::string(PANEL_CONTENT_WIDTH, ' ');
                }

                std::cout << " |";
            }

            std::cout << '\n';
        }

        std::cout << '+' << panelBorder << '+';

        if (hasRightPanel)
        {
            std::cout << "  +" << panelBorder << '+';
        }

        std::cout << "\n\n";
    }

    if (!statusMessage.empty())
    {
        std::cout << utils::console::YELLOW << statusMessage
            << utils::console::RESET << "\n\n";
    }

    std::cout << utils::console::BOLD
        << "Choose a room: "
        << utils::console::RESET;
}

}