using System;
using System.Collections.Generic;
using System.Linq;

namespace CourseProjectCS.Cards {
    internal static class CardFactory {
        private static readonly Dictionary<string, Func<BaseCard>> Creators = new(StringComparer.Ordinal) {
            ["mana-ray"] = static () => new ManaRayCard(),
            ["fireball"] = static () => new FireballCard(),
            ["barrier"] = static () => new BarrierCard(),
            ["magic-intuition"] = static () => new MagicIntuitionCard(),
            ["mana-flash"] = static () => new ManaSparkCard(),
            ["clone"] = static () => new CloneCard(),
            ["comet"] = static () => new CometCard(),
            ["ice-spear"] = static () => new IceSpearCard(),
            ["skillful-barrier"] = static () => new SkillfulBarrierCard(),
            ["fractal"] = static () => new FractalCard(),
            ["fire-storm"] = static () => new FireStormCard(),
            ["healing"] = static () => new HealingCard(),
            ["doom-stars"] = static () => new DoomStarsCard(),
            ["soul-siphon"] = static () => new SoulSiphonCard()
        };

        public static BaseCard Create(string cardId) {
            ArgumentException.ThrowIfNullOrWhiteSpace(cardId);

            if (!Creators.TryGetValue(cardId, out var creator)) {
                throw new ArgumentException($"Неизвестный идентификатор карты: {cardId}", nameof(cardId));
            }

            return creator();
        }

        public static IReadOnlyList<BaseCard> CreateRandomSelection(int count) {
            ArgumentOutOfRangeException.ThrowIfNegative(count);

            if (count > Creators.Count) {
                throw new ArgumentOutOfRangeException(nameof(count), $"Количество карт не может превышать размер каталога ({Creators.Count}).");
            }

            var shuffledCardIds = Creators.Keys.ToArray();

            for (var i = 0; i < count; i++) {
                var j = Random.Shared.Next(i, shuffledCardIds.Length);

                (shuffledCardIds[i], shuffledCardIds[j]) = (shuffledCardIds[j], shuffledCardIds[i]);
            }

            var cardOptions = new List<BaseCard>(count);

            for (var i = 0; i < count; i++) {
                cardOptions.Add(Create(shuffledCardIds[i]));
            }

            return cardOptions.AsReadOnly();
        }
    }
}