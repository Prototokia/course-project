// CourseProjectCPP.cpp: определяет точку входа для приложения.
//
#include "CourseProjectCPP.h"

namespace
{
    class DemoDamageEffect final : public combat::IEffect
    {
    private:
        std::int32_t m_damage;
        bool m_expired{ false };

    public:
        explicit DemoDamageEffect(std::int32_t damage)
            : m_damage{ damage }
        {
        }

        void Apply(combat::ITarget& target) override
        {
            target.TakeDamage(m_damage);
            m_expired = true;
        }

        [[nodiscard]] bool IsExpired() const override
        {
            return m_expired;
        }
    };
}

int main()
{
    std::cout << "\n========== std::array ==========\n";

    entities::Player statisticsPlayer{ 100, 50, 100 };

    auto statisticsManaRay = std::make_shared<cards::ManaRayCard>();
    auto statisticsBarrier = std::make_shared<cards::BarrierCard>();
    auto statisticsFireball = std::make_shared<cards::FireballCard>();

    statisticsPlayer.AddCardToDeck(statisticsManaRay);
    statisticsPlayer.AddCardToDeck(statisticsBarrier);
    statisticsPlayer.AddCardToDeck(statisticsFireball);

    const std::array<std::size_t, 3> deckStatistics = statisticsPlayer.GetDeckStatistics();

    std::cout << "Attack cards: " << deckStatistics[0] << '\n';
    std::cout << "Skill cards: " << deckStatistics[1] << '\n';
    std::cout << "Talent cards: " << deckStatistics[2] << '\n';

    std::cout << "\n========== std::map ==========\n";

    const std::map<std::string, std::size_t> deckComposition = statisticsPlayer.GetDeckComposition();

    for (const auto& [cardName, count] : deckComposition)
    {
        std::cout << cardName << ": " << count << '\n';
    }

    std::cout << "\n========== std::vector and std::span ==========\n";

    cards::CardPile spanPile{ cards::CardPile::CardPileType::eDeck, 4 };

    auto spanManaRay = std::make_shared<cards::ManaRayCard>();
    auto spanBarrier = std::make_shared<cards::BarrierCard>();
    auto spanFireball = std::make_shared<cards::FireballCard>();

    spanPile.AddCard(std::weak_ptr<cards::BaseCard>{ spanManaRay });
    spanPile.AddCard(std::weak_ptr<cards::BaseCard>{ spanBarrier });
    spanPile.AddCard(std::weak_ptr<cards::BaseCard>{ spanFireball });

    auto expiredCard = std::make_shared<cards::BarrierCard>();

    spanPile.AddCard(std::weak_ptr<cards::BaseCard>{ expiredCard });

    expiredCard.reset();

    const std::span<const std::weak_ptr<cards::BaseCard>> cardView =
        spanPile.GetCards();

    std::cout << "Cards in span: " << cardView.size() << '\n';

    for (const auto& weakCard : cardView)
    {
        auto card = weakCard.lock();

        if (card)
        {
            std::cout << card->GetName() << '\n';
        }
    }

    std::cout << "\n========== std::list ==========\n";

    entities::Player effectPlayer{ 100, 50, 100 };

    effectPlayer.AddEffect(std::make_unique<DemoDamageEffect>(15));

    std::cout << "Health before effect: " << effectPlayer.GetCurrentHealth() << '\n';

    effectPlayer.ApplyEffects();

    std::cout << "Health after effect: " << effectPlayer.GetCurrentHealth() << '\n';

    effectPlayer.RemoveExpiredEffects();

    effectPlayer.ApplyEffects();

    std::cout << "Health after expired effect removal: " << effectPlayer.GetCurrentHealth() << '\n';

    std::cout << "\n========== Algorithms ==========\n";
    std::vector<std::weak_ptr<cards::BaseCard>> activeCards;

    std::ranges::copy_if(
        cardView,
        std::back_inserter(activeCards),
        [](const std::weak_ptr<cards::BaseCard>& weakCard)
        {
            return !weakCard.expired();
        }
    );

    std::cout << "Active cards after filtering: " << activeCards.size() << '\n';

    std::vector<std::string> activeCardNames;

    std::ranges::transform(
        activeCards,
        std::back_inserter(activeCardNames),
        [](const std::weak_ptr<cards::BaseCard>& weakCard)
        {
            auto card = weakCard.lock();

            return card ? std::string{ card->GetName() } : std::string{};
        }
    );

    std::cout << "Transformed card names:\n";

    for (const auto& name : activeCardNames)
    {
        std::cout << name << '\n';
    }

    std::cout << "\n========== Sort ==========\n";

    shop::ShopCatalog<cards::BaseCard> sortingShop;

    sortingShop.AddOffer(std::make_unique<cards::ManaRayCard>(), entities::Coins{ 50 }, 3);

    sortingShop.AddOffer(std::make_unique<cards::BarrierCard>(), entities::Coins{ 35 }, 2);

    sortingShop.AddOffer(std::make_unique<cards::FireballCard>(), entities::Coins{ 75 }, 1);

    sortingShop.SortOffersByPrice();

    for (std::size_t i = 0; i < sortingShop.GetOfferCount(); ++i)
    {
        std::cout << sortingShop.GetPrototype(i).GetName() << " - " << sortingShop.GetPrice(i) << '\n';
    }

    std::cout << "\n========== std::variant and std::visit ==========\n";

    cards::CardPile searchPile{ cards::CardPile::CardPileType::eDeck, 2 };

    auto searchManaRay = std::make_shared<cards::ManaRayCard>();
    auto searchBarrier = std::make_shared<cards::BarrierCard>();

    searchPile.AddCard(std::weak_ptr<cards::BaseCard>{ searchBarrier });
    searchPile.AddCard(std::weak_ptr<cards::BaseCard>{ searchManaRay });

    cards::CardPile::CardSearchCriteria searchByName{std::string_view{ "Barrier" }};

    cards::CardPile::CardSearchCriteria searchByType{cards::BaseCard::CardType::eAttack};

    auto foundByName = searchPile.FindFirstCard(searchByName).lock();

    if (foundByName)
    {
        std::cout << "Found by name: " << foundByName->GetName() << '\n';
    }

    auto foundByType = searchPile.FindFirstCard(searchByType).lock();

    if (foundByType)
    {
        std::cout << "Found by type: " << foundByType->GetName() << '\n';
    }

    std::cout << "\n========== Lambda Captures ==========\n";

    std::int32_t capturedValue = 10;

    auto captureByValue = [capturedValue]()
        {
            return capturedValue;
        };

    auto captureByReference = [&capturedValue]()
        {
            return capturedValue;
        };

    capturedValue = 25;

    std::cout << "Original variable: " << capturedValue << '\n';
    std::cout << "Captured by value: " << captureByValue() << '\n';
    std::cout << "Captured by reference: " << captureByReference() << '\n';

    std::cout << "\n========== std::function ==========\n";

    entities::Player healingPlayer{ 100, 50, 100 };

    healingPlayer.TakeDamage(60);

    std::cout << "Initial health: " << healingPlayer.GetCurrentHealth() << '\n';

    healingPlayer.SetHealingFunction(
        [](std::int32_t currentHealth, std::int32_t maxHealth, std::int32_t healAmount)
        {
            return std::min(currentHealth + healAmount, maxHealth);
        }
    );

    healingPlayer.Heal(10);

    std::cout << "Health with normal healing function: " << healingPlayer.GetCurrentHealth() << '\n';

    healingPlayer.SetHealingFunction(
        [](std::int32_t currentHealth, std::int32_t maxHealth, std::int32_t healAmount)
        {
            return std::min(currentHealth + healAmount * 2, maxHealth);
        }
    );

    healingPlayer.Heal(10);

    std::cout << "Health with enhanced healing function: " << healingPlayer.GetCurrentHealth() << '\n';

    healingPlayer.SetHealingFunction({});

    healingPlayer.Heal(10);

    std::cout << "Health with original healing policy: " << healingPlayer.GetCurrentHealth() << '\n';

    std::cout << "\n========== Generic Lambda ==========\n";

    const auto printValue = [](const auto& value)
        {
            std::cout << value << '\n';
        };

    printValue(42);

    printValue(std::string{ "Generic lambda example" });

    printValue(entities::Coins{ 75 });

	return 0;
}
