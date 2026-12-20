#pragma once

#include "cards/cardpile.hpp"
#include "combat/itarget.hpp"
#include "combat/ieffectreceiver.hpp"
#include "cards/basecard.hpp"
#include "combat/baseeffect.hpp"


#include <iostream>
#include <memory>
#include <map>
#include <list>
#include <cstddef>
#include <limits>
#include <stdexcept>

namespace entities
{

class Player : public combat::ITarget, public combat::IEffectReceiver
{
private:
	static constexpr int BASE_HEALTH = 0;
	static constexpr int BASE_BLOCK = 0;
	static constexpr int BASE_MANA = 0;
	static constexpr int BASE_COINS = 0;
	static constexpr int BASE_CAPACITY = 1;
	static constexpr int MAX_HAND_SIZE = 10;
	static constexpr int CARDS_PER_TURN = 5;

	int m_maxHealth{ BASE_HEALTH };
	int m_currentHealth{ BASE_HEALTH };

	int m_maxMana{ BASE_MANA };
	int m_currentMana{ BASE_MANA };

	int m_coins{ BASE_COINS };
	int m_block{ BASE_BLOCK };

	cards::CardPile m_deck{ cards::CardPile::CardPileType::eDeck, BASE_CAPACITY };
	cards::CardPile m_hand{ cards::CardPile::CardPileType::eHand, BASE_CAPACITY };
	cards::CardPile m_discard{ cards::CardPile::CardPileType::eDiscard, BASE_CAPACITY };
	cards::CardPile m_draw{ cards::CardPile::CardPileType::eDraw, BASE_CAPACITY };

	std::vector<std::shared_ptr<cards::BaseCard>> m_ownedCards;

	std::list<std::unique_ptr<combat::BaseEffect>> m_effects;

public:
	Player(int health, int mana, int coins);

	Player()                         = delete;
	Player(const Player&)            = delete;
	Player(Player&&)                 = delete;
	Player& operator=(const Player&) = delete;
	Player& operator=(Player&&)      = delete;

	~Player() noexcept override = default;

	void TakeDamage(int damageAmount) override;
	void Heal(int healAmount);

	void GainMana(int manaAmount);
	bool TrySpendMana(int manaAmount);

	void GainCoins(int coinsAmount);
	bool TrySpendCoins(int coinsAmount);

	void GainBlock(int blockAmout);
	void ResetBlock() noexcept;

	bool DrawCard();
	void AddCardToDeck(const std::shared_ptr<cards::BaseCard>& card);
	bool RemoveCardFromDeck(int cardIndex);
	void PrepareForCombat();

	void StartTurn(int cardsToDraw);
	bool PlayCard(int cardIndex, std::span<combat::ITarget* const> targets);
	void EndTurn();

	void AddEffect(std::unique_ptr<combat::BaseEffect> effect) override;
	void ApplyEffects(combat::EffectContext& context) override;
	void RemoveExpiredEffects(bool isCombatEnd = false) override;

	[[nodiscard]]
	std::vector<const combat::BaseEffect*> GetEffects() const override;

	[[nodiscard]] std::map<std::string, std::size_t> GetDeckComposition() const;

	[[nodiscard]] int GetMaxHealth() const
	{
		return m_maxHealth;
	}

	[[nodiscard]] int GetCurrentHealth() const
	{
		return m_currentHealth;
	}

	[[nodiscard]] int GetMaxMana() const
	{
		return m_maxMana;
	}

	[[nodiscard]] int GetCurrentMana() const
	{
		return m_currentMana;
	}

	[[nodiscard]] int GetCoins() const
	{
		return m_coins;
	}

	[[nodiscard]] int GetBlock() const
	{
		return m_block;
	}

	[[nodiscard]]
	int GetDeckCardCount() const
	{
		return m_deck.GetCount();
	}

	[[nodiscard]]
	std::shared_ptr<cards::BaseCard> GetDeckCardAt(int index) const
	{
		return m_deck.GetCardAt(index).lock();
	}

	[[nodiscard]]
	int GetHandCardCount() const
	{
		return m_hand.GetCount();
	}

	[[nodiscard]]
	std::shared_ptr<cards::BaseCard> GetHandCardAt(int index) const
	{
		return m_hand.GetCardAt(index).lock();
	}
};

} // namespace entities
