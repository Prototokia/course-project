using CourseProjectCS.Cards;
using CourseProjectCS.Entities;
using System;
using System.Collections.Generic;

namespace CourseProjectCS.Dungeon.Rooms.Shop {
    internal sealed class ShopCatalog {
        public const int CardPrice = 50;
        public const int CardRemovalPrice = 50;
        public const int OfferCount = 5;

        private readonly List<Offer> _offers = [];

        public IReadOnlyList<Offer> Offers => _offers;

        public ShopCatalog() {
            var cards = CardFactory.CreateRandomSelection(OfferCount);

            foreach (var card in cards) {
                _offers.Add(new Offer(card, CardPrice, 1));
            }
        }

        public bool TryPurchase(int offerIndex, Player player) {
            ArgumentNullException.ThrowIfNull(player);

            if (offerIndex < 0 || offerIndex >= _offers.Count) {
                return false;
            }

            return _offers[offerIndex].TryPurchase(player);
        }

        public bool TryRemoveCard(int cardIndex, Player player) {
            ArgumentNullException.ThrowIfNull(player);

            if (cardIndex < 0 || cardIndex >= player.Deck.Count) {
                return false;
            }

            if (!player.TrySpendCoins(CardRemovalPrice)) {
                return false;
            }

            if (!player.RemoveCardFromDeck(cardIndex)) {
                player.GainCoins(CardRemovalPrice);
                return false;
            }

            return true;
        }
    }
}