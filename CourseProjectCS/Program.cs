using CourseProjectCS.Cards;
using CourseProjectCS.Combat;
using CourseProjectCS.Entities;
using CourseProjectCS.Exceptions;
using CourseProjectCS.Policies;
using CourseProjectCS.Shop;
using CourseProjectCS.Utils;
using System.Collections.Generic;
using System.IO;
using System.Runtime.CompilerServices;
using System.Runtime.InteropServices;
using CardCollection = System.Collections.Generic.List<CourseProjectCS.Cards.BaseCard>;

namespace CourseProjectCS {
    internal sealed class DemoDamageEffect : IEffect {
        private readonly int _damage;

        public bool IsExpired { get; private set; }

        public DemoDamageEffect(int damage) {
            _damage = damage;
        }

        public void Apply(ITarget target) {
            if (IsExpired) {
                return;
            }

            target.TakeDamage(_damage);
            IsExpired = true;
        }
    }
    internal class Program {
        static void Main(string[] args) {
            Console.WriteLine("\n========== Массив T[] ==========");

            Player statisticsPlayer = new Player(100, 50, 100);

            statisticsPlayer.AddCardToDeck(new ManaRayCard("Mana Ray", "Наносит 5 урона", 1, 5));
            statisticsPlayer.AddCardToDeck(new BarrierCard("Barrier", "Даёт 5 защиты", 1, 5));
            statisticsPlayer.AddCardToDeck(new FireballCard("Fireball", "Наносит 12 урона", 2, 12));
            statisticsPlayer.AddCardToDeck(new MagicIntuitionCard("Magic Intuition", "Добирает карты", 1, 2));

            int[] deckStatistics = statisticsPlayer.DeckStatistics;

            Console.WriteLine($"Карты Attack: {deckStatistics[0]}");
            Console.WriteLine($"Карты Skill: {deckStatistics[1]}");
            Console.WriteLine($"Карты Talent: {deckStatistics[2]}");

            Console.WriteLine("\n========== SortedDictionary ==========");

            SortedDictionary<string, int> deckComposition = statisticsPlayer.DeckComposition;

            foreach (var entry in deckComposition) {
                Console.WriteLine($"{entry.Key}: {entry.Value}");
            }

            Console.WriteLine("\n========== List, Span и ReadOnlySpan ==========");

            List<BaseCard> spanSource = new List<BaseCard> { new ManaRayCard("Mana Ray", "Наносит 5 урона", 1, 5), new BarrierCard("Barrier", "Даёт 5 защиты", 1, 5) };

            Span<BaseCard> writableSpan = CollectionsMarshal.AsSpan(spanSource);

            writableSpan[0] = new FireballCard("Fireball", "Наносит 12 урона", 2, 12);

            Console.WriteLine($"Изменённый элемент Span: {spanSource[0].Name}");

            CardPile spanPile = new CardPile(CardPileType.Deck);

            spanPile.AddCard(new ManaRayCard("Mana Ray", "Наносит 5 урона", 1, 5));
            spanPile.AddCard(new BarrierCard("Barrier", "Даёт 5 защиты", 1, 5));
            spanPile.AddCard(new FireballCard("Fireball", "Наносит 12 урона", 2, 12));

            ReadOnlySpan<BaseCard> readOnlyCards = spanPile.CardsReadOnlySpan;

            Console.WriteLine($"Количество карт в ReadOnlySpan: {readOnlyCards.Length}");

            foreach (BaseCard card in readOnlyCards) {
                Console.WriteLine(card.Name);
            }

            Console.WriteLine("\n========== LinkedList ==========");

            Player effectPlayer = new Player(100, 50, 100);

            effectPlayer.AddEffect(new DemoDamageEffect(15));

            Console.WriteLine($"Здоровье до применения эффекта: {effectPlayer.CurrentHealth}");

            effectPlayer.ApplyEffects();

            Console.WriteLine($"Здоровье после применения эффекта: {effectPlayer.CurrentHealth}");

            effectPlayer.RemoveExpiredEffects();

            effectPlayer.ApplyEffects();

            Console.WriteLine($"Здоровье после удаления эффекта: {effectPlayer.CurrentHealth}");

            Console.WriteLine("\n========== Алгоритмы и LINQ ==========");

            ManaRayCard algorithmManaRay = new ManaRayCard("Mana Ray", "Наносит 5 урона", 1, 5);
            BarrierCard algorithmBarrier = new BarrierCard("Barrier", "Даёт 5 защиты", 1, 5);
            FireballCard algorithmFireball = new FireballCard("Fireball", "Наносит 12 урона", 2, 12);
            MagicIntuitionCard algorithmIntuition = new MagicIntuitionCard("Magic Intuition", "Добирает карты", 1, 2);

            List<BaseCard> algorithmCards = new List<BaseCard> { algorithmManaRay, algorithmBarrier, algorithmFireball, algorithmIntuition };

            Console.WriteLine($"Минимальная стоимость: {algorithmCards.Min(card => card.Cost)}");
            Console.WriteLine($"Максимальная стоимость: {algorithmCards.Max(card => card.Cost)}");

            BaseCard? minimumCard = algorithmCards.MinBy(card => card.Value);
            BaseCard? maximumCard = algorithmCards.MaxBy(card => card.Value);

            Console.WriteLine($"Карта с минимальным значением: {minimumCard?.Name}");
            Console.WriteLine($"Карта с максимальным значением: {maximumCard?.Name}");

            Console.WriteLine($"Индекс Barrier: {algorithmCards.IndexOf(algorithmBarrier)}");
            Console.WriteLine($"Содержит Fireball: {algorithmCards.Contains(algorithmFireball)}");

            BaseCard? foundWithFind = algorithmCards.Find(card => card.Type == CardType.Skill);
            BaseCard? foundWithLinq = algorithmCards.FirstOrDefault(card => card.Value > 10);

            Console.WriteLine($"Find: {foundWithFind?.Name ?? "Карта не найдена"}");
            Console.WriteLine($"FirstOrDefault: {foundWithLinq?.Name ?? "Карта не найдена"}");

            List<BaseCard> attackCards = algorithmCards
                .Where(card => card.Type == CardType.Attack)
                .ToList();

            Console.WriteLine($"Количество атакующих карт после фильтрации: {attackCards.Count}");

            List<string> cardNames = algorithmCards
                .Select(card => card.Name)
                .ToList();

            Console.WriteLine("Названия карт после преобразования:");

            foreach (string name in cardNames) {
                Console.WriteLine(name);
            }

            bool hasTalentCards = algorithmCards.Any(card => card.Type == CardType.Talent);

            Console.WriteLine($"Есть карты типа Talent: {(hasTalentCards ? "Да" : "Нет")}");

            Console.WriteLine("Карты, отсортированные через OrderBy:");

            foreach (BaseCard card in algorithmCards.OrderBy(card => card.Cost)) {
                Console.WriteLine($"{card.Name} - стоимость: {card.Cost}");
            }

            List<BaseCard> removableCards = algorithmCards.ToList();

            bool removedCard = removableCards.Remove(algorithmBarrier);

            Console.WriteLine($"Barrier удалена: {(removedCard ? "Да" : "Нет")}");

            int removedAttackCards = removableCards.RemoveAll(card => card.Type == CardType.Attack);

            Console.WriteLine($"Удалено атакующих карт: {removedAttackCards}");
            Console.WriteLine($"Осталось карт: {removableCards.Count}");

            Console.WriteLine("\n========== Сортировка предложений магазина ==========");

            ShopCatalog<BaseCard> sortingShop = new ShopCatalog<BaseCard>();

            sortingShop.AddOffer(new ManaRayCard("Mana Ray", "Наносит 5 урона", 1, 5), new Coins(50), 3);
            sortingShop.AddOffer(new BarrierCard("Barrier", "Даёт 5 защиты", 1, 5), new Coins(35), 2);
            sortingShop.AddOffer(new FireballCard("Fireball", "Наносит 12 урона", 2, 12), new Coins(75), 1);

            sortingShop.SortOffersByPrice();

            for (int i = 0; i < sortingShop.OfferCount; i++) {
                var offer = sortingShop[i];

                Console.WriteLine($"{offer.cardName} - {offer.price}");
            }

            Console.WriteLine("\n========== Abstract Record и Switch ==========");

            CardPile searchPile = new CardPile(CardPileType.Deck);

            searchPile.AddCard(new ManaRayCard("Mana Ray", "Наносит 5 урона", 1, 5));
            searchPile.AddCard(new BarrierCard("Barrier", "Даёт 5 защиты", 1, 5));
            searchPile.AddCard(new FireballCard("Fireball", "Наносит 12 урона", 2, 12));

            CardSearchCriteria searchByName = new NameSearchCriteria("Barrier");

            CardSearchCriteria searchByType = new TypeSearchCriteria(CardType.Attack);

            BaseCard? foundByName = searchPile.FindFirstCard(searchByName);

            BaseCard? foundByType = searchPile.FindFirstCard(searchByType);

            Console.WriteLine($"Поиск по названию: {foundByName?.Name ?? "Карта не найдена"}");

            Console.WriteLine($"Поиск по типу: {foundByType?.Name ?? "Карта не найдена"}");

            Console.WriteLine("\n========== Делегат Func ==========");

            Player healingPlayer = new Player(100, 50, 100);

            healingPlayer.TakeDamage(60);

            Console.WriteLine($"Начальное здоровье: {healingPlayer.CurrentHealth}");

            healingPlayer.HealingFunction = (currentHealth, maxHealth, healAmount) => Math.Min(currentHealth + healAmount, maxHealth);

            healingPlayer.Heal(10);

            Console.WriteLine($"Здоровье при обычном лечении: {healingPlayer.CurrentHealth}");

            healingPlayer.HealingFunction = (currentHealth, maxHealth, healAmount) => Math.Min(currentHealth + healAmount * 2, maxHealth);

            healingPlayer.Heal(10);

            Console.WriteLine($"Здоровье при усиленном лечении: {healingPlayer.CurrentHealth}");

            healingPlayer.HealingFunction = null;

            healingPlayer.Heal(10);

            Console.WriteLine($"Здоровье при использовании HealingPolicy: {healingPlayer.CurrentHealth}");

            Console.WriteLine("\n========== Захват переменных ==========");

            int capturedValue = 10;

            Func<int> getCapturedValue = () => capturedValue;

            Console.WriteLine($"Значение до изменения: {capturedValue}");

            capturedValue = 25;

            Console.WriteLine($"Значение после изменения: {capturedValue}");
            Console.WriteLine($"Значение внутри лямбды: {getCapturedValue()}");

            Console.WriteLine("\n========== Обобщённый метод вместо обобщенной лямбды ==========");

            double integerPercent = NumericUtils.Percent(3, 12);

            Console.WriteLine($"Процент для целых чисел: {integerPercent}%");

            double floatingPercent = NumericUtils.Percent(1.5, 6.0);

            Console.WriteLine($"Процент для дробных чисел: {floatingPercent}%");
        }
    }
}
