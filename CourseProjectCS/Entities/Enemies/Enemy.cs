using CourseProjectCS.Combat;
using CourseProjectCS.Combat.Effects;
using CourseProjectCS.Combat.Intents;
using System;
using System.Collections.Generic;
using System.Linq;

namespace CourseProjectCS.Entities.Enemies {
    internal class Enemy : ITarget, IEffectReceiver, IDamageDealer {
        private readonly string _name;
        private readonly List<IIntent> _intents = [];
        private readonly LinkedList<BaseEffect> _effects = new();

        private int _currentIntentIndex;
        private int _block;

        public string Name => _name;

        public int MaxHealth { get; }
        public int CurrentHealth { get; private set; }

        public int Block => _block;

        public IIntent? CurrentIntent => _intents.Count == 0 ? null : _intents[_currentIntentIndex];

        public IReadOnlyList<BaseEffect> Effects => Array.AsReadOnly(_effects.ToArray());

        public Enemy(string name, int health) {
            ArgumentException.ThrowIfNullOrEmpty(name);
            ArgumentOutOfRangeException.ThrowIfNegativeOrZero(health);

            _name = name;
            MaxHealth = health;
            CurrentHealth = health;
        }

        public void TakeDamage(int damageAmount) {
            ArgumentOutOfRangeException.ThrowIfNegative(damageAmount);

            var absorbedDamage = Math.Min(_block, damageAmount);
            _block -= absorbedDamage;

            var remainingDamage = damageAmount - absorbedDamage;
            CurrentHealth = Math.Max(0, CurrentHealth - remainingDamage);
        }

        public void Heal(int healAmount) {
            ArgumentOutOfRangeException.ThrowIfNegative(healAmount);

            var availableHealth = MaxHealth - CurrentHealth;
            CurrentHealth += Math.Min(healAmount, availableHealth);
        }

        public void GainBlock(int blockAmount) {
            ArgumentOutOfRangeException.ThrowIfNegative(blockAmount);

            _block = checked(_block + blockAmount);
        }

        public void ResetBlock() {
            _block = 0;
        }

        public void AddIntent(IIntent? intent) {
            if (intent is null) {
                return;
            }

            _intents.Add(intent);
        }

        public void AdvanceIntent() {
            if (_intents.Count == 0) {
                return;
            }

            _currentIntentIndex = (_currentIntentIndex + 1) % _intents.Count;
        }

        public void PerformTurn(ITarget target) {
            ArgumentNullException.ThrowIfNull(target);

            if (CurrentHealth <= 0) {
                return;
            }

            var currentIntent = CurrentIntent;

            if (currentIntent is null) {
                return;
            }

            currentIntent.Execute(this, target);

            AdvanceIntent();
        }

        public void AddEffect(BaseEffect effect) {
            if (effect is null) {
                return;
            }

            _effects.AddFirst(effect);
        }

        public void ApplyEffects(EffectContext context) {
            ArgumentNullException.ThrowIfNull(context);

            foreach (var effect in _effects) {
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