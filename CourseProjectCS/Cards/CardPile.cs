using System;
using System.Collections.Generic;
using System.Numerics;
using System.Runtime.InteropServices;
using System.Text;

namespace CourseProjectCS.Cards {
    internal class CardPile {
        private readonly List<BaseCard> _cards = [];
        public CardPileType Type { get; }
        public int Count => _cards.Count;
        public BaseCard this[int index] => _cards[index];
        public ReadOnlySpan<BaseCard> CardsReadOnlySpan => CollectionsMarshal.AsSpan(_cards);
        public CardPile(CardPileType type) {
            Type = type;
        }

        public override string ToString() {
            return $"Колода карт: {Type}. Количество карт: {_cards.Count}";
        }
        public void AddCard(BaseCard? card) {
            if (card == null) {
                Console.WriteLine("Нельзя добавить null");

                return;
            }
            
            _cards.Add(card);
        }

        public BaseCard? RemoveCardAt(int index) {
            if (index < 0 || index >= _cards.Count) {
                Console.WriteLine("Индекс выходит за границы.");

                return null;
            }
            var removedCard = _cards[index];
            
            _cards.RemoveAt(index);

            return removedCard;
        }

        public BaseCard? DrawCard() {
            if (_cards.Count == 0) {
                Console.WriteLine("Стопка пуста, добирать нечего.");

                return null;
            }
            var drawedCard = _cards[_cards.Count - 1];

            _cards.RemoveAt(_cards.Count - 1);

            return drawedCard;
        }

        public void Shuffle() {
            if (_cards.Count < 2) {
                Console.WriteLine("Слишком мало карт для тасовки");

                return;
            }
            for (int i = _cards.Count - 1; i > 0; i--) {
                int j = Random.Shared.Next(i + 1);

                (_cards[i], _cards[j]) = (_cards[j],  _cards[i]);
            }
        }

        public BaseCard? FindFirstCard(string name) {
            return _cards.FirstOrDefault(card => card.Name == name);
        }

        public BaseCard? FindFirstCard(CardType cardType) {
            return _cards.FirstOrDefault(card => card.Type == cardType);
        }

        public BaseCard? FindFirstCard(CardSearchCriteria criteria) {
            return criteria switch {
                NameSearchCriteria nameSearchCriteria => _cards.FirstOrDefault(card => card.Name == nameSearchCriteria.Name),

                TypeSearchCriteria typeSearchCriteria => _cards.FirstOrDefault(card => card.Type == typeSearchCriteria.Type),

                _ => throw new ArgumentException("Неизвестный критерий поиска", nameof(criteria))
            };
        }

        public bool HasCardOfType(CardType cardType) {
            return _cards.Any(card => card.Type == cardType);
        }
    }
}
