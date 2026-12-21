using System;
using System.Collections.Generic;
using System.Text;

namespace CourseProjectCS.Combat.Effects {
    internal abstract class BaseEffect {
        private readonly string _name;

        public EffectDurationType DurationType { get; }
        public int RemainingTurns { get; private set; }

        protected BaseEffect(string name, EffectDurationType durationType, int remainingTurns) {
            ArgumentNullException.ThrowIfNull(name);

            if (remainingTurns < 0) {
                throw new ArgumentOutOfRangeException(nameof(remainingTurns), "Длительность эффекта не может быть отрицательной.");
            }

            _name = name;
            DurationType = durationType;
            RemainingTurns = remainingTurns;

            switch (durationType) {
                case EffectDurationType.Turns:
                    if (RemainingTurns <= 0) {
                        throw new ArgumentOutOfRangeException(nameof(remainingTurns), "Эффект с ограниченной длительностью должен действовать хотя бы один ход.");
                    }
                    break;

                case EffectDurationType.UntilCombatEnd:
                    RemainingTurns = 0;
                    break;

                default:
                    throw new ArgumentOutOfRangeException(nameof(durationType), "Неизвестный тип длительности эффекта.");
            }
        }

        public abstract void Apply(EffectContext context);

        public bool IsExpired(bool isCombatEnd = false) {
            if (isCombatEnd) {
                return true;
            }

            return DurationType == EffectDurationType.Turns && RemainingTurns == 0;
        }

        public void AdvanceTurn() {
            if (DurationType == EffectDurationType.Turns && RemainingTurns > 0) {
                RemainingTurns--;
            }
        }

        public virtual string Describe() {
            return _name;
        }
    }
}
