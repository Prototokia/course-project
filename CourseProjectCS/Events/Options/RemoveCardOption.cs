using CourseProjectCS.Entities;
using System;

namespace CourseProjectCS.Events.Options {
    internal sealed class RemoveCardOption : IEventOption {
        private readonly int _healthLoss;
        private readonly string _description;

        public RemoveCardOption(int healthLoss, string description) {
            ArgumentOutOfRangeException.ThrowIfNegative(healthLoss);
            ArgumentException.ThrowIfNullOrEmpty(description);

            _healthLoss = healthLoss;
            _description = description;
        }

        public bool CanChoose(Player player) {
            return player.Deck.Count > 0;
        }

        public bool RequiresCardSelection => true;

        public EventAction? Execute(Player player, int? cardIndex = null) {
            if (!cardIndex.HasValue ||
                cardIndex.Value < 0 ||
                cardIndex.Value >= player.Deck.Count) {

                return null;
            }

            if (!player.RemoveCardFromDeck(cardIndex.Value)) {
                return null;
            }

            if (_healthLoss > 0) {
                player.TakeDamage(_healthLoss);
            }

            return EventAction.None;
        }

        public string Description => _description;
    }
}