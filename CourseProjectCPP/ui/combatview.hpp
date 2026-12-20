#pragma once

#include "combat/combatcontroller.hpp"
#include "combat/battlereward.hpp"
#include "entities/enemy.hpp"
#include "entities/player.hpp"
#include "combat/ieffectreceiver.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace ui
{

class CombatView final
{
private:
    static constexpr std::size_t PANEL_WIDTH = 38;
    static constexpr std::size_t PANEL_CONTENT_WIDTH = PANEL_WIDTH - 4;

    [[nodiscard]]
    static std::vector<std::string> WrapText(std::string_view text, std::size_t width);

    static void RenderPanels(const std::vector<std::vector<std::string>>& panels, const std::vector<std::string_view>& titleColors);

    [[nodiscard]]
    static std::vector<std::string> CreateEnemyPanel(const entities::Enemy& enemy, std::size_t index);

    [[nodiscard]]
    static std::vector<std::string> CreateCardPanel(const cards::BaseCard& card, std::size_t index);

public:
    void RenderCombatScreen(const entities::Player& player, const std::vector<std::unique_ptr<entities::Enemy>>& enemies, int round, bool canPlayerAct, std::string_view statusMessage = {}) const;

    void RenderTargetSelection(const std::vector<std::unique_ptr<entities::Enemy>>& enemies) const;

    void RenderCombatResult(combat::CombatController::CombatState state) const;

    void RenderRewards(const combat::BattleReward& reward) const;

    [[nodiscard]]
    static std::string DescribeEffects(const combat::IEffectReceiver& receiver);
};

}
