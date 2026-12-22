using CourseProjectCS.Cards;
using CourseProjectCS.Entities;
using System;

namespace CourseProjectCS.Dungeon.Rooms.Shop {
    internal sealed class Offer {
        private readonly BaseCard _cardPrototype;

        public BaseCard Card => _cardPrototype;
        public int Price { get; }
        public int Stock { get; private set; }

        public bool IsInStock => Stock > 0;

        public Offer(BaseCard cardPrototype, int price, int stock) {
            ArgumentNullException.ThrowIfNull(cardPrototype);
            ArgumentOutOfRangeException.ThrowIfNegative(price);
            ArgumentOutOfRangeException.ThrowIfNegative(stock);

            _cardPrototype = cardPrototype;
            Price = price;
            Stock = stock;
        }

        public bool TryPurchase(Player player) {
            ArgumentNullException.ThrowIfNull(player);

            if (!IsInStock || player.Coins < Price) {
                return false;
            }

            var purchasedCard = _cardPrototype.Clone();

            if (!player.TrySpendCoins(Price)) {
                return false;
            }

            player.AddCardToDeck(purchasedCard);

            Stock--;

            return true;
        }
    }
}
