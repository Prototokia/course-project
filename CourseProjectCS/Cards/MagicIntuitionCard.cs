using CourseProjectCS.Combat;
using CourseProjectCS.Combat.Effects;
using CourseProjectCS.Entities;

namespace CourseProjectCS.Cards {
    internal sealed class MagicIntuitionCard : BaseCard {
        private const int ManaCost = 2;
        private const int InitialValue = 1;
        private const int UpgradeCostReduction = 1;
        private const int UpgradeDrawBonus = 1;

        public MagicIntuitionCard() : base("Магическая интуиция", "Добирать 1 дополнительную карту в начале каждого хода", CardType.Talent, ManaCost, InitialValue) {}

        protected override bool ApplyEffect(Player player, IReadOnlyList<ITarget> targets) {
            player.AddEffect(new DrawCardPerTurnEffect(Value));

            return true;
        }

        protected override bool ApplyUpgrade() {
            Cost -= UpgradeCostReduction;
            Value += UpgradeDrawBonus;

            TextAbility = $"Добирать {Value} дополнительные карты в начале каждого хода";

            return true;
        }

        public override BaseCard Clone() {
            return (MagicIntuitionCard)MemberwiseClone();
        }

        public override string Describe() {
            return base.Describe()
                + $"\nЭффект: добирать {Value} дополнительные карты в начале каждого хода.";
        }
    }
}