using System;
using System.Collections.Generic;
using System.Linq;

namespace CourseProjectCS.Cards {
    internal class CardPile {
        private readonly List<BaseCard> _cards = [];
        public CardPileType Type { get; }
        public int Count => _cards.Count;
        public IReadOnlyList<BaseCard> Cards => _cards;
        public BaseCard this[int index] => _cards[index];
        public CardPile(CardPileType type) { Type = type; }

        public override string ToString() {
            return $"Стопка карт: {Type}. Количество карт: {_cards.Count}";
        }
        public void AddCard(BaseCard card) {
            ArgumentNullException.ThrowIfNull(card);

            _cards.Add(card);
        }

        public BaseCard? RemoveCardAt(int index) {
            if (index < 0 || index >= _cards.Count) 
                return null;
            
            var removedCard = _cards[index];
            
            _cards.RemoveAt(index);

            return removedCard;
        }

        public BaseCard? DrawCard() {
            if (_cards.Count == 0) 
                return null;
            
            var drawnCard = _cards[_cards.Count - 1];

            _cards.RemoveAt(_cards.Count - 1);

            return drawnCard;
        }

        public void Shuffle() {
            if (_cards.Count < 2) 
                return;

            for (int i = _cards.Count - 1; i > 0; i--) {
                int j = Random.Shared.Next(i + 1);

                (_cards[i], _cards[j]) = (_cards[j],  _cards[i]);
            }
        }

        public void Clear() {
            _cards.Clear();
        }

        public bool HasCardOfType(CardType cardType) {
            return _cards.Any(card => card.Type == cardType);
        }
    }
}
