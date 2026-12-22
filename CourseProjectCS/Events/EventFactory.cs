using System;
using System.Collections.Generic;

namespace CourseProjectCS.Events {
    internal static class EventFactory {
        private static readonly Dictionary<string, Func<RandomEvent>> Creators = new(StringComparer.Ordinal) {
            ["witch-deal"] = static () => new WitchDealEvent(),
            ["altar-of-forgetting"] = static () => new AltarOfForgettingEvent(),
            ["broken-anvil"] = static () => new BrokenAnvilEvent(),
            ["treasure-chest"] = static () => new TreasureChestEvent()
        };

        private static readonly string[] EventIds = [
            "witch-deal",
            "altar-of-forgetting",
            "broken-anvil",
            "treasure-chest"
        ];

        public static RandomEvent Create(string eventId) {
            ArgumentException.ThrowIfNullOrWhiteSpace(eventId);

            if (!Creators.TryGetValue(eventId, out var creator)) {
                throw new ArgumentException($"Неизвестный идентификатор события: {eventId}", nameof(eventId));
            }

            return creator();
        }

        public static RandomEvent CreateRandom() {
            var randomIndex = Random.Shared.Next(EventIds.Length);

            return Create(EventIds[randomIndex]);
        }
    }
}