namespace CourseProjectCS.Combat.Effects {
    internal class StrengthEffect : BaseEffect {
        private int _stacks;

        public int Stacks => _stacks;

        public StrengthEffect(EffectDurationType durationType, int remainingTurns, int stacks) : base("Strength", durationType, remainingTurns) 
        {
            ArgumentOutOfRangeException.ThrowIfNegativeOrZero(stacks);

            _stacks = stacks;
        }

        public void IncreaseStacks(int amount) {
            if (amount <= 0 || amount > int.MaxValue - _stacks) {
                throw new ArgumentOutOfRangeException(nameof(amount), "Некорректное увеличение силы.");
            }

            _stacks += amount;
        }

        public override void Apply(EffectContext context) {
            if (context.Trigger != EffectTrigger.OutgoingDamage || context.Amount <= 0)
                return;

            if (_stacks > int.MaxValue - context.Amount) {
                throw new OverflowException("Переполнение значения урона.");
            }

            context.Amount += _stacks;
        }

        public override string Describe() {
            return $"Strength x{_stacks}";
        }
    }
}
