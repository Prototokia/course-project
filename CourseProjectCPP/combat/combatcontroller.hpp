#pragma once

#include "entities/enemy.hpp"
#include "entities/player.hpp"

#include <optional>
#include <span>

namespace combat
{

class CombatController final
{
public:
	enum class CombatState
	{
		eNotStarted,
		ePlayerTurn,
		eEnemyTurn,
		ePlayerVictory,
		ePlayerDefeat
	};

private:
	static constexpr int DEFAULT_CARDS_PER_TURN = 5;

	entities::Player& m_player;

	std::vector<std::unique_ptr<entities::Enemy>>& m_enemies;

	const int m_cardsPerTurn;

	CombatState m_state{ CombatState::eNotStarted };

	bool m_playerCanAct{ true };

	void UpdateCombatState();
	
	void ClearCombatEffects();

public:
	CombatController(entities::Player& player, std::vector<std::unique_ptr<entities::Enemy>>& enemies, int cardsPerTurn = DEFAULT_CARDS_PER_TURN);

	CombatController() = delete;

	CombatController(const CombatController&) = delete;
	CombatController(CombatController&&) = delete;

	CombatController& operator=(const CombatController&) = delete;
	CombatController& operator=(CombatController&&) = delete;

	~CombatController() noexcept = default;

	void CheckCombatResult() noexcept;
	void StartCombat();
	void RunEnemyPhase();
	void FinishCombat(CombatState result);

	bool TryPlayCard(int cardIndex, std::span<ITarget* const> targets);

	bool TryPlayCard(int cardIndex, std::optional<std::size_t> targetIndex);

	[[nodiscard]] bool IsCombatFinished() const noexcept;

	[[nodiscard]] CombatState GetCombatState() const noexcept
	{
		return m_state;
	}

	bool CanPlayerAct() const noexcept
	{
		return m_playerCanAct;
	}
};

}