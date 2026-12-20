#pragma once

#include "combat/itarget.hpp"

#include <iostream>
#include <cstdint>
#include <memory>
#include <string>
#include <cstddef>
#include <string_view>
#include <span>

namespace entities
{
	class Player;
}

namespace cards
{

class BaseCard
{
public:
	enum class CardType
	{
		eNone,
		eAttack,
		eSkill,
		eTalent,
	};

private:
	static constexpr auto BASE_NAME = "noname";
	static constexpr auto BASE_TEXT_ABILITY = "noability";
	static constexpr auto BASE_COST = 0;
	static constexpr auto BASE_VALUE = 0;

	std::string m_name{ BASE_NAME };
	std::string m_textAbility{ BASE_TEXT_ABILITY };
	CardType m_cardType{ CardType::eNone };
	int m_manaCost{ BASE_COST };
    int m_value{ BASE_VALUE };
	bool m_isUpgraded{ false };
    bool m_isPlayedThisCombat{ false };

public:
	BaseCard(std::string_view name, std::string_view textAbility, CardType cardType, int cost, int value);
	BaseCard() = default;
    virtual ~BaseCard() noexcept = default;

	bool Play(entities::Player& player, std::span<combat::ITarget* const> targets);
	bool Upgrade();
    void ResetCombatUsage() noexcept;

	virtual std::unique_ptr<BaseCard> Clone() const = 0;
	virtual std::string Describe() const;

    friend std::ostream& operator<<(std::ostream& out, const BaseCard& card);
	
    [[nodiscard]] std::string_view GetName() const
    {
        return m_name;
    }

    [[nodiscard]] std::string_view GetTextAbility() const
    {
        return m_textAbility;
    }

    [[nodiscard]] CardType GetCardType() const
    {
        return m_cardType;
    }

    [[nodiscard]] int GetCost() const
    {
        return m_manaCost;
    }

    [[nodiscard]] int GetValue() const
    {
        return m_value;
    }

    [[nodiscard]]
    bool IsUpgraded() const noexcept
    {
        return m_isUpgraded;
    }

    [[nodiscard]]
    bool HasBeenPlayedThisCombat() const noexcept
    {
        return m_isPlayedThisCombat;
    }

    void SetName(std::string_view name)
    {
        m_name = name;
    }

    void SetTextAbility(std::string_view textAbility)
    {
        m_textAbility = textAbility;
    }

    void SetCardType(CardType cardType)
    {
        m_cardType = cardType;
    }

    void SetCost(int manaCost)
    {
        m_manaCost = manaCost;
    }

    void SetValue(int value)
    {
        m_value = value;
    }

    [[nodiscard]]
    virtual bool RequiresTargetSelection() const noexcept
    {
        return false;
    }

protected:
    BaseCard(const BaseCard& other) = default;
    BaseCard(BaseCard&& other) noexcept = default;

    BaseCard& operator=(const BaseCard& other) = default;
    BaseCard& operator=(BaseCard&& other) noexcept = default;

    virtual bool ApplyEffect(entities::Player& player, std::span<combat::ITarget* const> targets) = 0;
    virtual bool ApplyUpgrade() = 0;
    
    std::string Header() const;

    [[nodiscard]] bool isUpgraded() const 
    {
        return m_isUpgraded;
    }
};

}