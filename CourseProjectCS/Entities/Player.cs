using CourseProjectCS.Cards;
using CourseProjectCS.Combat;
using CourseProjectCS.Combat.Effects;
using CourseProjectCS.Entities.Enemies;
using System;
using System.Collections.Generic;
using System.Text;

namespace CourseProjectCS.Entities {
    internal class Player : ITarget, IEffectReceiver {
        private const int MaxHandSize = 10;
        private readonly LinkedList<BaseEffect> _effects = new();

        public IReadOnlyList<BaseEffect> Effects {
            get {
                return Array.AsReadOnly(_effects.ToArray());
            }
        }
        private readonly CardPile _deck = new CardPile(CardPileType.Deck);
        private readonly CardPile _hand = new CardPile(CardPileType.Hand);
        private readonly CardPile _draw = new CardPile(CardPileType.Draw);
        private readonly CardPile _discard = new CardPile(CardPileType.Discard);
        public int MaxHealth { get; private set; }
        public int CurrentHealth { get; private set; }
        public int MaxMana { get; private set; }
        public int CurrentMana { get; private set; }
        public int CurrentBlock { get; private set; }
        private int _coins;
        public int Coins => _coins;
        public IReadOnlyList<BaseCard> Deck => _deck.Cards;
        public IReadOnlyList<BaseCard> Hand => _hand.Cards;
        public int DrawPileSize => _draw.Count;
        public int DiscardPileSize => _discard.Count;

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
            ArgumentOutOfRangeException.ThrowIfNegativeOrZero(health);
            ArgumentOutOfRangeException.ThrowIfNegative(mana);
            ArgumentOutOfRangeException.ThrowIfNegative(coins);

            MaxHealth = health;
            CurrentHealth = MaxHealth;
            MaxMana = mana;
            CurrentMana = MaxMana;
            _coins = coins;
        }

        public override string ToString() {
            return $"Характеристики игрока. Текущее здоровье: {CurrentHealth}, Текущая мана: {CurrentMana}, Текущее количество монет: {_coins}.\n" +
                $"Количество карт в колоде: {_deck.Count}\n" +
                $"Количество карт в руке: {_hand.Count}\n" +
                $"Количество карт в доборе: {_draw.Count}\n" +
                $"Количество карт в сбросе: {_discard.Count}\n";
        }

        public void TakeDamage(int damageAmount) {
            ArgumentOutOfRangeException.ThrowIfNegative(damageAmount);

            int blockedDamage = Math.Min(CurrentBlock, damageAmount);
            CurrentBlock -= blockedDamage;

            int remainingDamage = damageAmount - blockedDamage;
            CurrentHealth = Math.Max(0, CurrentHealth - remainingDamage);
        }

        public void Heal(int healAmount) {
            ArgumentOutOfRangeException.ThrowIfNegative(healAmount);

            int missingHealth = MaxHealth - CurrentHealth;
            CurrentHealth += Math.Min(missingHealth, healAmount);
        }

        public void GainBlock(int amount) {
            ArgumentOutOfRangeException.ThrowIfNegative(amount);

            CurrentBlock += amount;
        }

        public void ResetBlock() {
            CurrentBlock = 0;
        }

        public bool TrySpendMana(int amount) {
            ArgumentOutOfRangeException.ThrowIfNegative(amount);

            if (CurrentMana < amount)
                return false;

            CurrentMana -= amount;
            return true;
        }

        public void GainMana(int amount) {
            ArgumentOutOfRangeException.ThrowIfNegative(amount);

            CurrentMana += amount;
        }

        public bool TrySpendCoins(int amount) {
            ArgumentOutOfRangeException.ThrowIfNegative(amount);

            if (_coins < amount) 
                return false;
            

            _coins -= amount;
            return true;
        }

        public void GainCoins(int amount) {
            ArgumentOutOfRangeException.ThrowIfNegative(amount);

            _coins += amount;
        }

        public bool DrawCard() {
            if (_draw.Count == 0) {
                if (_discard.Count == 0) {
                    return false;
                }

                while (_discard.Count > 0) {
                    var card = _discard.DrawCard();

                    if (card is null) {
                        continue;
                    }

                    if (card.Type == CardType.Talent && card.HasBeenPlayedThisCombat) {
                        continue;
                    }

                    _draw.AddCard(card);
                }

                if (_draw.Count == 0) {
                    return false;
                }

                _draw.Shuffle();
            }

            var drawnCard = _draw.DrawCard();

            if (drawnCard is null) {
                return false;
            }

            if (_hand.Count >= MaxHandSize) {
                _discard.AddCard(drawnCard);
                return true;
            }

            _hand.AddCard(drawnCard);
            return true;
        }

        public bool PlayCard(int cardIndex, IReadOnlyList<ITarget>? targets = null) {
            if (cardIndex < 0 || cardIndex >= _hand.Count) {
                return false;
            }

            var card = _hand[cardIndex];

            if (!card.Play(this, targets)) {
                return false;
            }

            _hand.RemoveCardAt(cardIndex);
            _discard.AddCard(card);

            return true;
        }

        public void AddCardToDeck(BaseCard card) {
            ArgumentNullException.ThrowIfNull(card);

            _deck.AddCard(card);
        }

        public bool RemoveCardFromDeck(int cardIndex) {
            return _deck.RemoveCardAt(cardIndex) is not null;
        }

        public void PrepareForCombat() {
            _hand.Clear();
            _draw.Clear();
            _discard.Clear();

            foreach (var card in _deck.Cards) {
                card.ResetCombatUsage();
                _draw.AddCard(card);
            }

            _draw.Shuffle();

            CurrentMana = MaxMana;
            ResetBlock();
            _effects.Clear();
        }

        public void StartTurn(int cardsToDraw) {
            ArgumentOutOfRangeException.ThrowIfNegative(cardsToDraw);

            CurrentMana = MaxMana;
            ResetBlock();

            for (int i = 0; i < cardsToDraw; i++) {
                DrawCard();
            }
        }

        public void EndTurn() {
            while (_hand.Count > 0) {
                var card = _hand.RemoveCardAt(_hand.Count - 1);

                if (card is not null) {
                    _discard.AddCard(card);
                }
            }

            CurrentMana = 0;
        }

        public void AddEffect(BaseEffect effect) {
            ArgumentNullException.ThrowIfNull(effect);

            _effects.AddFirst(effect);
        }

        public void ApplyEffects(EffectContext context) {
            ArgumentNullException.ThrowIfNull(context);

            foreach (BaseEffect effect in _effects) {
                effect.Apply(context);
            }
        }

        public void RemoveExpiredEffects(bool isCombatEnd = false) {
            if (!isCombatEnd) {
                foreach (var effect in _effects) {
                    effect.AdvanceTurn();
                }
            }

            var current = _effects.First;

            while (current is not null) {
                var next = current.Next;

                if (current.Value.IsExpired(isCombatEnd)) {
                    _effects.Remove(current);
                }

                current = next;
            }
        }
    }
}
