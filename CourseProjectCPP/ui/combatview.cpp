#include "ui/combatview.hpp"

#include "cards/basecard.hpp"
#include "combat/baseeffect.hpp"
#include "combat/iintent.hpp"
#include "utils/consolecolor.hpp"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <string>
#include <utility>

namespace ui
{

std::vector<std::string> CombatView::WrapText(std::string_view text, std::size_t width)
{
    std::vector<std::string> lines;
    std::string currentLine;
    std::size_t position = 0;

    while (position < text.size())
    {
        while (position < text.size()
            && std::isspace(static_cast<unsigned char>(text[position])))
        {
            ++position;
        }

        if (position == text.size())
        {
            break;
        }

        std::size_t wordEnd = text.find_first_of(" \t\r\n", position);

        if (wordEnd == std::string_view::npos)
        {
            wordEnd = text.size();
        }

        std::string word{ text.substr(position, wordEnd - position) };
        position = wordEnd;

        while (word.size() > width)
        {
            if (!currentLine.empty())
            {
                lines.push_back(std::move(currentLine));
                currentLine.clear();
            }

            lines.push_back(word.substr(0, width));
            word.erase(0, width);
        }

        if (word.empty())
        {
            continue;
        }

        if (currentLine.empty())
        {
            currentLine = std::move(word);
        }
        else if (currentLine.size() + 1 + word.size() <= width)
        {
            currentLine += ' ';
            currentLine += word;
        }
        else
        {
            lines.push_back(std::move(currentLine));
            currentLine = std::move(word);
        }
    }

    if (!currentLine.empty() || lines.empty())
    {
        lines.push_back(std::move(currentLine));
    }

    return lines;
}

std::string CombatView::DescribeEffects(const combat::IEffectReceiver& receiver)
{
    const auto effects = receiver.GetEffects();

    if (effects.empty())
    {
        return "None";
    }

    std::string description;

    for (const auto* effect : effects)
    {
        if (!effect)
        {
            continue;
        }

        if (!description.empty())
        {
            description += ", ";
        }

        description += effect->Describe();

        if (effect->GetDurationType() == combat::BaseEffect::DurationType::eTurns)
        {
            const int remainingTurns = effect->GetRemainingTurns();

            description += " (" + std::to_string(remainingTurns);
            description += remainingTurns == 1 ? " turn)" : " turns)";
        }
        else
        {
            description += " (until combat ends)";
        }
    }

    return description.empty() ? "None" : description;
}

void CombatView::RenderPanels(const std::vector<std::vector<std::string>>& panels, const std::vector<std::string_view>& titleColors)
{
    for (std::size_t i = 0; i < panels.size(); i += 2)
    {
        const bool hasRightPanel = i + 1 < panels.size();

        std::vector<std::string> leftLines;
        std::vector<std::string> rightLines;

        for (const auto& line : panels[i])
        {
            auto wrapped = WrapText(line, PANEL_CONTENT_WIDTH);
            leftLines.insert(leftLines.end(), wrapped.begin(), wrapped.end());
        }

        if (hasRightPanel)
        {
            for (const auto& line : panels[i + 1])
            {
                auto wrapped = WrapText(line, PANEL_CONTENT_WIDTH);
                rightLines.insert(rightLines.end(), wrapped.begin(), wrapped.end());
            }
        }

        const std::size_t rowCount = std::max(leftLines.size(), rightLines.size());
        const std::string border(PANEL_WIDTH - 2, '-');

        std::cout << '+' << border << '+';

        if (hasRightPanel)
        {
            std::cout << "  +" << border << '+';
        }

        std::cout << '\n';

        for (std::size_t row = 0; row < rowCount; ++row)
        {
            std::cout << "| ";

            if (row < leftLines.size())
            {
                if (row == 0)
                {
                    std::cout << titleColors[i];
                }

                std::cout << leftLines[row];

                if (row == 0)
                {
                    std::cout << utils::console::RESET;
                }

                std::cout << std::string(
                    PANEL_CONTENT_WIDTH - leftLines[row].size(), ' ');
            }
            else
            {
                std::cout << std::string(PANEL_CONTENT_WIDTH, ' ');
            }

            std::cout << " |";

            if (hasRightPanel)
            {
                std::cout << "  | ";

                if (row < rightLines.size())
                {
                    if (row == 0)
                    {
                        std::cout << titleColors[i + 1];
                    }

                    std::cout << rightLines[row];

                    if (row == 0)
                    {
                        std::cout << utils::console::RESET;
                    }

                    std::cout << std::string(
                        PANEL_CONTENT_WIDTH - rightLines[row].size(), ' ');
                }
                else
                {
                    std::cout << std::string(PANEL_CONTENT_WIDTH, ' ');
                }

                std::cout << " |";
            }

            std::cout << '\n';
        }

        std::cout << '+' << border << '+';

        if (hasRightPanel)
        {
            std::cout << "  +" << border << '+';
        }

        std::cout << "\n\n";
    }
}

std::vector<std::string> CombatView::CreateEnemyPanel(const entities::Enemy& enemy, std::size_t index)
{
    std::vector<std::string> lines;

    lines.push_back('[' + std::to_string(index + 1) + "] " + std::string{ enemy.GetName() });
    lines.push_back("HP: " + std::to_string(enemy.GetCurrentHealth())
        + '/' + std::to_string(enemy.GetMaxHealth()));
    lines.push_back("BLOCK: " + std::to_string(enemy.GetBlock()));

    if (enemy.GetCurrentHealth() <= 0)
    {
        lines.emplace_back("DEFEATED");
    }
    else if (const auto* intent = enemy.GetCurrentIntent())
    {
        lines.push_back("Intent: " + intent->GetDescription());
    }

    lines.push_back("Effects: " + DescribeEffects(enemy));

    return lines;
}

std::vector<std::string> CombatView::CreateCardPanel(
    const cards::BaseCard& card,
    std::size_t index)
{
    std::vector<std::string> lines;

    lines.push_back('[' + std::to_string(index + 1) + "] " + std::string{ card.GetName() });

    std::string typeName;

    switch (card.GetCardType())
    {
    case cards::BaseCard::CardType::eAttack:
        typeName = "ATTACK";
        break;

    case cards::BaseCard::CardType::eSkill:
        typeName = "SKILL";
        break;

    case cards::BaseCard::CardType::eTalent:
        typeName = "TALENT";
        break;

    default:
        typeName = "UNKNOWN";
        break;
    }

    lines.push_back(typeName + " | " + std::to_string(card.GetCost()) + " MANA");

    if (card.IsUpgraded())
    {
        lines.emplace_back("UPGRADED");
    }

    lines.emplace_back(card.GetTextAbility());

    return lines;
}

void CombatView::RenderCombatScreen(const entities::Player& player, const std::vector<std::unique_ptr<entities::Enemy>>& enemies, int round, bool canPlayerAct, std::string_view statusMessage) const
{
    utils::console::Clear();

    std::cout << utils::console::BOLD << utils::console::CYAN
        << "============================== COMBAT | ROUND " << round
        << " ==============================\n"
        << utils::console::RESET << '\n';

    const int health = player.GetCurrentHealth();
    const int maxHealth = player.GetMaxHealth();

    const auto healthColor = health <= maxHealth / 4
        ? utils::console::RED
        : health <= maxHealth / 2
        ? utils::console::YELLOW
        : utils::console::GREEN;

    std::cout << utils::console::BOLD << "PLAYER  " << utils::console::RESET
        << "HP: " << healthColor << health << '/' << maxHealth << utils::console::RESET
        << "     MANA: " << utils::console::BLUE
        << player.GetCurrentMana() << '/' << player.GetMaxMana() << utils::console::RESET
        << "     BLOCK: " << utils::console::CYAN
        << player.GetBlock() << utils::console::RESET << '\n';

    const std::string playerEffects = "Effects: " + DescribeEffects(player);

    for (const auto& line : WrapText(playerEffects, PANEL_WIDTH * 2 + 2))
    {
        std::cout << line << '\n';
    }

    std::cout << '\n';

    std::cout << utils::console::BOLD << utils::console::RED
        << "ENEMIES" << utils::console::RESET << "\n\n";

    std::vector<std::vector<std::string>> enemyPanels;
    std::vector<std::string_view> enemyColors;

    enemyPanels.reserve(enemies.size());
    enemyColors.reserve(enemies.size());

    for (std::size_t i = 0; i < enemies.size(); ++i)
    {
        if (!enemies[i])
        {
            continue;
        }

        enemyPanels.push_back(CreateEnemyPanel(*enemies[i], i));

        enemyColors.push_back(enemies[i]->GetCurrentHealth() > 0
            ? utils::console::RED
            : utils::console::GRAY);
    }

    RenderPanels(enemyPanels, enemyColors);

    if (!statusMessage.empty())
    {
        std::cout << utils::console::YELLOW << statusMessage
            << utils::console::RESET << "\n\n";
    }

    if (!canPlayerAct)
    {
        std::cout << utils::console::RED << utils::console::BOLD
            << "YOU ARE STUNNED! Your turn is skipped."
            << utils::console::RESET << "\n\n";

        return;
    }

    std::cout << utils::console::BOLD << utils::console::GREEN
        << "YOUR HAND" << utils::console::RESET << "\n\n";

    std::vector<std::vector<std::string>> cardPanels;
    std::vector<std::string_view> cardColors;

    const int handSize = player.GetHandCardCount();

    cardPanels.reserve(static_cast<std::size_t>(handSize));
    cardColors.reserve(static_cast<std::size_t>(handSize));

    for (int i = 0; i < handSize; ++i)
    {
        const auto card = player.GetHandCardAt(i);

        if (!card)
        {
            continue;
        }

        cardPanels.push_back(CreateCardPanel(*card, static_cast<std::size_t>(i)));

        switch (card->GetCardType())
        {
        case cards::BaseCard::CardType::eAttack:
            cardColors.push_back(utils::console::RED);
            break;

        case cards::BaseCard::CardType::eSkill:
            cardColors.push_back(utils::console::BLUE);
            break;

        case cards::BaseCard::CardType::eTalent:
            cardColors.push_back(utils::console::MAGENTA);
            break;

        default:
            cardColors.push_back(utils::console::GRAY);
            break;
        }
    }

    if (cardPanels.empty())
    {
        std::cout << "No cards in hand.\n\n";
    }
    else
    {
        RenderPanels(cardPanels, cardColors);
    }

    std::cout << "[0] End turn\n\n";
}

void CombatView::RenderTargetSelection(
    const std::vector<std::unique_ptr<entities::Enemy>>& enemies) const
{
    utils::console::Clear();

    std::cout << utils::console::BOLD << utils::console::CYAN
        << "======================= SELECT TARGET =======================\n"
        << utils::console::RESET << '\n';

    std::vector<std::vector<std::string>> enemyPanels;
    std::vector<std::string_view> enemyColors;

    for (std::size_t i = 0; i < enemies.size(); ++i)
    {
        if (!enemies[i] || enemies[i]->GetCurrentHealth() <= 0)
        {
            continue;
        }

        enemyPanels.push_back(CreateEnemyPanel(*enemies[i], i));
        enemyColors.push_back(utils::console::RED);
    }

    RenderPanels(enemyPanels, enemyColors);

    std::cout << "[0] Cancel\n\n";
}

void CombatView::RenderCombatResult(combat::CombatController::CombatState state) const
{
    utils::console::Clear();

    std::cout << utils::console::BOLD << utils::console::CYAN
        << "============================== COMBAT FINISHED ==============================\n"
        << utils::console::RESET << '\n';

    switch (state)
    {
    case combat::CombatController::CombatState::ePlayerVictory:
        std::cout << utils::console::GREEN << utils::console::BOLD
            << "PLAYER VICTORY!\n" << utils::console::RESET;
        break;

    case combat::CombatController::CombatState::ePlayerDefeat:
        std::cout << utils::console::RED << utils::console::BOLD
            << "PLAYER DEFEAT!\n" << utils::console::RESET;
        std::cout << "No reward received.\n";
        break;

    default:
        std::cout << utils::console::YELLOW << "COMBAT NOT FINISHED.\n"
            << utils::console::RESET;
        break;
    }
}

void CombatView::RenderRewards(const combat::BattleReward& reward) const
{
    std::cout << '\n' << utils::console::BOLD << utils::console::YELLOW
        << "BATTLE REWARD" << utils::console::RESET << "\n\n";

    std::cout << "Coins: " << utils::console::YELLOW << reward.GetCoins()
        << utils::console::RESET << "\n\n";

    const auto& cardOptions = reward.GetCardOptions();

    std::vector<std::vector<std::string>> cardPanels;
    std::vector<std::string_view> cardColors;

    for (std::size_t i = 0; i < cardOptions.size(); ++i)
    {
        if (!cardOptions[i])
        {
            continue;
        }

        cardPanels.push_back(CreateCardPanel(*cardOptions[i], i));

        switch (cardOptions[i]->GetCardType())
        {
        case cards::BaseCard::CardType::eAttack:
            cardColors.push_back(utils::console::RED);
            break;

        case cards::BaseCard::CardType::eSkill:
            cardColors.push_back(utils::console::BLUE);
            break;

        case cards::BaseCard::CardType::eTalent:
            cardColors.push_back(utils::console::MAGENTA);
            break;

        default:
            cardColors.push_back(utils::console::GRAY);
            break;
        }
    }

    RenderPanels(cardPanels, cardColors);
}

}