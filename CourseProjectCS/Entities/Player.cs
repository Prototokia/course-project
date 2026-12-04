using CourseProjectCS.Cards;
using CourseProjectCS.Combat;
using CourseProjectCS.Policies;
using CourseProjectCS.Exceptions;
using System;
using System.Collections.Generic;
using System.Text;

namespace CourseProjectCS.Entities {
    internal class Player : ITarget {
        private const int MaxHandSize = 10;
        private const int CardTypesCount = 3;
        private readonly LinkedList<IEffect> _effects = new();
        private readonly CardPile _deck = new CardPile(CardPileType.Deck);
        private readonly CardPile _hand = new CardPile(CardPileType.Hand);
        private readonly CardPile _draw = new CardPile(CardPileType.Draw);
        private readonly CardPile _discard = new CardPile(CardPileType.Discard);
        public int MaxHealth { get; private set; }
        public int CurrentHealth { get; private set; }
        public int MaxMana { get; private set; }
        public int CurrentMana { get; private set; }
        public int MaxCoins { get; private set; }
        public int CurrentCoins { get; private set; }
        public Func<int, int, int, int>? HealingFunction { get; set; }
        public IHealingPolicy HealingPolicy { get; set; } = new StandardHealingPolicy();

        public int[] DeckStatistics {
            get {
                int[] statistics = new int[CardTypesCount];

                for (int i = 0; i < _deck.Count; i++) {
                    switch (_deck[i].Type) {
                        case CardType.Attack:
                            statistics[0]++;
                            break;
                        case CardType.Skill:
                            statistics[1]++;
                            break;
                        case CardType.Talent:
                            statistics[2]++;
                            break;
                    }
                }

                return statistics;
            }
        }

        public SortedDictionary<string, int> DeckComposition {
            get {
                SortedDictionary<string, int> composition = new();

                for (int i = 0; i < _deck.Count; i++) {
                    if (!composition.ContainsKey(_deck[i].Name)) {
                        composition.Add(_deck[i].Name, 0);
                    }
                    composition[_deck[i].Name]++;
                }

                return composition;
            }
        }

        public Player(int health, int mana, int coins) {
            MaxHealth = health;
            CurrentHealth = MaxHealth;
            MaxMana = mana;
            CurrentMana = MaxMana;
            MaxCoins = coins;
            CurrentCoins = MaxCoins;
            HealingFunction = null;
        }

        public override string ToString() {
            return $"Характеристики игрока. Текущее здоровье: {CurrentHealth}, Текущая мана: {CurrentMana}, Текущее количество монет: {CurrentCoins}.\n" +
                $"Количество карт в колоде: {_deck.Count}\n" +
                $"Количество карт в руке: {_hand.Count}\n" +
                $"Количество карт в доборе: {_draw.Count}\n" +
                $"Количество карт в сбросе: {_discard.Count}\n";
        }

        public void TakeDamage(int damageAmount) {
            if (damageAmount < 0) {
                throw new InvalidAmountException("Количество урона не может быть отрицательным");
            }
            
            CurrentHealth -= damageAmount;

            if (CurrentHealth < 0) CurrentHealth = 0;
        }

        public void Heal(int healAmount) {
            if (healAmount < 0) {
                throw new InvalidAmountException("Количество лечения не может быть отрицательным");
            }

            if (HealingFunction is not null) {
                CurrentHealth = HealingFunction(CurrentHealth, MaxHealth, healAmount);
                return;
            }

            CurrentHealth = HealingPolicy.CalculateNewHealth(CurrentHealth, MaxHealth, healAmount);
        }

        public bool DrawCard() {
            if (_draw.Count == 0) {
                if (_discard.Count == 0) {
                    Console.WriteLine("Стопки добора и сброса пусты. Добирать нечего");

                    return false;
                }

                while (_discard.Count > 0) {
                    var recycledCard = _discard.DrawCard();

                    if (recycledCard != null) {
                        _draw.AddCard(recycledCard);
                    }
                }

                _draw.Shuffle();
            }

            var drawedCard = _draw.DrawCard();

            if (drawedCard == null) {
                return false;
            }

            if (_hand.Count >= MaxHandSize) {
                Console.WriteLine("Рука заполнена!");

                _discard.AddCard(drawedCard);
            }
            else {
                _hand.AddCard(drawedCard);
            }

            return true;
        }

        public bool PlayCard(int cardIndex) {
            if (cardIndex < 0 || cardIndex >= _hand.Count) {
                Console.WriteLine("Индекс карты невалиден.");

                return false;
            }

            var cardToPlay = _hand[cardIndex];

            if (!cardToPlay.Play(this)) {
                return false;
            }

            _hand.RemoveCardAt(cardIndex);
            _discard.AddCard(cardToPlay);

            return true;
        }

        public void AddCardToDeck(BaseCard card) {
            _deck.AddCard(card);
        }

        public void PrepareForCombat() {
            for (int i = 0; i < _deck.Count; i++) {
                _draw.AddCard(_deck[i]);
            }
        }
        public bool TrySpendMana(int amount) {
            if (amount < 0)
                return false;

            if (CurrentMana < amount)
                return false;

            CurrentMana -= amount;
            return true;
        }

        public void GainMana(int amount) {
            if (amount < 0)
                return;

            CurrentMana = Math.Min(MaxMana, CurrentMana + amount);
        }

        public void AddEffect(IEffect effect) {
            if (effect == null)
                throw new ArgumentNullException();

            _effects.AddFirst(effect);
        }

        public void ApplyEffects() {
            foreach (var effect in _effects) {
                effect.Apply(this);
            }
        }

        public void RemoveExpiredEffects() {
            var current = _effects.First;

            while (current != null) {
                var next = current.Next;

                if (current.Value.IsExpired) {
                    _effects.Remove(current);
                }

                current = next;
            }
        }
    }
}
