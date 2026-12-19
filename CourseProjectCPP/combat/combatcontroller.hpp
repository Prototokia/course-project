#pragma once

#include "entities/enemy.hpp"
#include "entities/player.hpp"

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
	entities::Player& m_player;

	std::vector<std::unique_ptr<entities::Enemy>>& m_enemies;

	const int m_cardsPerTurn;

	CombatState m_state{ CombatState::eNotStarted };

	bool m_playerCanAct{ true };

	void UpdateCombatState();
	
	void ClearCombatEffects();

public:
	CombatController(entities::Player& player, std::vector<std::unique_ptr<entities::Enemy>>& enemies, int cardsPerTurn);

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