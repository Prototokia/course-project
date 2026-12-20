#include "combatcontroller.hpp"
#include "combat/itarget.hpp"

#include <algorithm>
#include <stdexcept>
#include <array>
#include <span>
#include <vector>

namespace combat
{

CombatController::CombatController(entities::Player& player, std::vector<std::unique_ptr<entities::Enemy>>& enemies, int cardsPerTurn)
	: m_player{ player }
	, m_enemies{ enemies }
	, m_cardsPerTurn{ cardsPerTurn }
{
	if (cardsPerTurn < 0)
	{
		throw std::invalid_argument("Cards per turn cannot be negative.");
	}

	const bool hasNullEnemy = std::ranges::any_of(
		m_enemies,
		[](const auto& enemy)
		{
			return !enemy;
		}
	);

	if (hasNullEnemy)
	{
		throw std::invalid_argument("Enemy collection cannot contain null pointers.");
	}
}

void CombatController::UpdateCombatState()
{
	if (IsCombatFinished())
	{
		return;
	}

	if (m_player.GetCurrentHealth() <= 0)
	{
		FinishCombat(CombatState::ePlayerDefeat);
		return;
	}

	const bool hasAliveEnemy = std::ranges::any_of(
		m_enemies,
		[](const auto& enemy)
		{
			return enemy && enemy->GetCurrentHealth() > 0;
		}
	);

	if (!hasAliveEnemy)
	{
		FinishCombat(CombatState::ePlayerVictory);
	}
}

void CombatController::ClearCombatEffects()
{
	m_player.RemoveExpiredEffects(true);

	for (const auto& enemy : m_enemies)
	{
		if (enemy)
		{
			enemy->RemoveExpiredEffects(true);
		}
	}
}

void CombatController::CheckCombatResult() noexcept
{
	if (m_state == CombatState::eNotStarted)
	{
		return;
	}

	UpdateCombatState();
}

void CombatController::StartCombat()
{
	if (m_state != CombatState::eNotStarted)
	{
		throw std::logic_error("Combat has already been started.");
	}

	UpdateCombatState();

	if (IsCombatFinished())
	{
		return;
	}

	m_player.PrepareForCombat();

	m_player.StartTurn(m_cardsPerTurn);

	m_state = CombatState::ePlayerTurn;

	EffectContext startContext{
		EffectTrigger::eTurnStart,
		m_player
	};

	m_player.ApplyEffects(startContext);

	EffectContext actionContext{
		EffectTrigger::eActionCheck,
		m_player
	};

	m_player.ApplyEffects(actionContext);

	m_playerCanAct = actionContext.canAct;

	UpdateCombatState();
}

void CombatController::RunEnemyPhase()
{
	if (m_state != CombatState::ePlayerTurn)
	{
		throw std::logic_error("It is not the player's turn");
	}

	m_player.EndTurn();

	EffectContext playerEndContext{
		EffectTrigger::eTurnEnd,
		m_player
	};

	m_player.ApplyEffects(playerEndContext);
	m_player.RemoveExpiredEffects();

	UpdateCombatState();

	if (IsCombatFinished())
	{
		return;
	}

	m_state = CombatState::eEnemyTurn;
	m_playerCanAct = false;

	for (const auto& enemy : m_enemies)
	{
		if (enemy->GetCurrentHealth() <= 0)
		{
			continue;
		}

		enemy->ResetBlock();

		EffectContext enemyStartContext{
			EffectTrigger::eTurnStart,
			*enemy
		};

		enemy->ApplyEffects(enemyStartContext);

		if (enemy->GetCurrentHealth() <= 0)
		{
			UpdateCombatState();

			if (IsCombatFinished())
			{
				return;
			}

			continue;
		}

		EffectContext actionContext{
			EffectTrigger::eActionCheck,
			*enemy
		};

		enemy->ApplyEffects(actionContext);

		if (actionContext.canAct)
		{
			enemy->PerformTurn(m_player);

			UpdateCombatState();

			if (IsCombatFinished())
			{
				return;
			}
		}

		EffectContext enemyEndContext{
			EffectTrigger::eTurnEnd,
			*enemy
		};

		enemy->ApplyEffects(enemyEndContext);
		enemy->RemoveExpiredEffects();

		UpdateCombatState();

		if (IsCombatFinished())
		{
			return;
		}
	}

	m_player.StartTurn(m_cardsPerTurn);

	m_state = CombatState::ePlayerTurn;

	EffectContext playerStartContext{
		EffectTrigger::eTurnStart,
		m_player
	};

	m_player.ApplyEffects(playerStartContext);

	EffectContext actionContext{
		EffectTrigger::eActionCheck,
		m_player
	};

	m_player.ApplyEffects(actionContext);

	m_playerCanAct = actionContext.canAct;

	UpdateCombatState();
}

void CombatController::FinishCombat(CombatState result)
{
	if (IsCombatFinished())
	{
		return;
	}

	if (result != CombatState::ePlayerVictory && result != CombatState::ePlayerDefeat)
	{
		throw std::invalid_argument("Invalid combat result.");
	}

	m_state = result;

	ClearCombatEffects();
}

[[nodiscard]] bool CombatController::IsCombatFinished() const noexcept
{
	return m_state == CombatState::ePlayerVictory || m_state == CombatState::ePlayerDefeat;
}

bool CombatController::TryPlayCard(int cardIndex,std::span<ITarget* const> targets)
{
	if (m_state != CombatState::ePlayerTurn || !m_playerCanAct)
	{
		return false;
	}

	if (!m_player.PlayCard(cardIndex, targets))
	{
		return false;
	}

	UpdateCombatState();

	return true;
}

bool CombatController::TryPlayCard(int cardIndex, std::optional<std::size_t> targetIndex)
{
	if (targetIndex)
	{
		if (*targetIndex >= m_enemies.size())
		{
			return false;
		}

		auto& enemy = m_enemies[*targetIndex];

		if (!enemy || enemy->GetCurrentHealth() <= 0)
		{
			return false;
		}

		std::array<ITarget*, 1> targets{ enemy.get() };

		return TryPlayCard(cardIndex, std::span<ITarget* const>{ targets } );
	}

	std::vector<ITarget*> targets;

	for (const auto& enemy : m_enemies)
	{
		if (enemy && enemy->GetCurrentHealth() > 0)
		{
			targets.push_back(enemy.get());
		}
	}

	return TryPlayCard(cardIndex, std::span<ITarget* const>{ targets });
}

}