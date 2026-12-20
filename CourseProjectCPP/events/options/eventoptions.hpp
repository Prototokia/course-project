#pragma once

#include "events/ieventoption.hpp"

#include <string>

namespace events
{

class WitchFightOption final : public IEventOption
{
public:
    [[nodiscard]]
    bool CanChoose(const entities::Player& player) const override;

    [[nodiscard]]
    bool RequiresCardSelection() const noexcept override;

    [[nodiscard]]
    std::optional<EventAction> Execute(
        entities::Player& player,
        std::optional<std::size_t> cardIndex
    ) override;

    [[nodiscard]]
    std::string_view GetDescription() const noexcept override;
};


class PayCoinsOption final : public IEventOption
{
private:
    static constexpr int COINS_AMOUNT = 40;

public:
    [[nodiscard]]
    bool CanChoose(const entities::Player& player) const override;

    [[nodiscard]]
    bool RequiresCardSelection() const noexcept override;

    [[nodiscard]]
    std::optional<EventAction> Execute(
        entities::Player& player,
        std::optional<std::size_t> cardIndex
    ) override;

    [[nodiscard]]
    std::string_view GetDescription() const noexcept override;
};


class RemoveCardOption final : public IEventOption
{
private:
    int m_healthLoss;
    std::string m_description;

public:
    RemoveCardOption(int healthLoss, std::string_view description);

    [[nodiscard]]
    bool CanChoose(const entities::Player& player) const override;

    [[nodiscard]]
    bool RequiresCardSelection() const noexcept override;

    [[nodiscard]]
    std::optional<EventAction> Execute(
        entities::Player& player,
        std::optional<std::size_t> cardIndex
    ) override;

    [[nodiscard]]
    std::string_view GetDescription() const noexcept override;
};


class UpgradeRandomCardOption final : public IEventOption
{
private:
    static constexpr int HEALTH_LOSS = 3;

public:
    [[nodiscard]]
    bool CanChoose(const entities::Player& player) const override;

    [[nodiscard]]
    bool RequiresCardSelection() const noexcept override;

    [[nodiscard]]
    std::optional<EventAction> Execute(
        entities::Player& player,
        std::optional<std::size_t> cardIndex
    ) override;

    [[nodiscard]]
    std::string_view GetDescription() const noexcept override;
};


class NothingOption final : public IEventOption
{
public:
    [[nodiscard]]
    bool CanChoose(const entities::Player& player) const override;

    [[nodiscard]]
    bool RequiresCardSelection() const noexcept override;

    [[nodiscard]]
    std::optional<EventAction> Execute(
        entities::Player& player,
        std::optional<std::size_t> cardIndex
    ) override;

    [[nodiscard]]
    std::string_view GetDescription() const noexcept override;
};


class CardRewardOption final : public IEventOption
{
public:
    [[nodiscard]]
    bool CanChoose(const entities::Player& player) const override;

    [[nodiscard]]
    bool RequiresCardSelection() const noexcept override;

    [[nodiscard]]
    std::optional<EventAction> Execute(
        entities::Player& player,
        std::optional<std::size_t> cardIndex
    ) override;

    [[nodiscard]]
    std::string_view GetDescription() const noexcept override;
};


class GainCoinsOption final : public IEventOption
{
private:
    static constexpr int COINS_AMOUNT = 50;

public:
    [[nodiscard]]
    bool CanChoose(const entities::Player& player) const override;

    [[nodiscard]]
    bool RequiresCardSelection() const noexcept override;

    [[nodiscard]]
    std::optional<EventAction> Execute(
        entities::Player& player,
        std::optional<std::size_t> cardIndex
    ) override;

    [[nodiscard]]
    std::string_view GetDescription() const noexcept override;
};

}
