using CourseProjectCS.Entities;
using System;
using System.Collections.Generic;

namespace CourseProjectCS.Events.Options {
    internal sealed class UpgradeRandomCardOption : IEventOption {
        private const int HealthLoss = 3;

        public bool CanChoose(Player player) {
            foreach (var card in player.Deck) {
                if (!card.IsUpgraded) {
                    return true;
                }
            }

            return false;
        }

        public bool RequiresCardSelection => false;

        public EventAction? Execute(Player player, int? cardIndex = null) {
            var upgradeableCardIndices = new List<int>();

            for (var i = 0; i < player.Deck.Count; i++) {
                if (!player.Deck[i].IsUpgraded) {
                    upgradeableCardIndices.Add(i);
                }
            }

            if (upgradeableCardIndices.Count == 0) {
                return null;
            }

            var randomIndex = Random.Shared.Next(upgradeableCardIndices.Count);
            var selectedIndex = upgradeableCardIndices[randomIndex];

            var selectedCard = player.Deck[selectedIndex];

            if (!selectedCard.Upgrade()) {
                return null;
            }

            player.TakeDamage(HealthLoss);

            return EventAction.None;
        }

        public string Description => $"Улучшить случайную карту и потерять {HealthLoss} здоровья";
    }
}