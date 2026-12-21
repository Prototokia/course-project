using CourseProjectCS.Combat;
using CourseProjectCS.Combat.Effects;
using CourseProjectCS.Entities;

namespace CourseProjectCS.Cards {
    internal sealed class SoulSiphonCard : BaseCard {
        private const int ManaCost = 1;
        private const int InitialValue = 1;
        private const int UpgradeBonus = 1;
        private const int HealthCost = 2;

        public SoulSiphonCard() : base("Похищение души", $"Получать {InitialValue} маны и терять {HealthCost} здоровья в начале каждого хода", CardType.Talent, ManaCost, InitialValue) {}

        protected override bool ApplyEffect(Player player, IReadOnlyList<ITarget> targets) {
            player.AddEffect(new SoulSiphonEffect(Value, HealthCost));

            return true;
        }

        protected override bool ApplyUpgrade() {
            Value += UpgradeBonus;

            TextAbility = $"Получать {Value} маны и терять {HealthCost} здоровья в начале каждого хода";

            return true;
        }

        public override BaseCard Clone() {
            return (SoulSiphonCard)MemberwiseClone();
        }

        public override string Describe() {
            return base.Describe()
                + $"\nЭффект: получать {Value} маны и терять {HealthCost} здоровья в начале каждого хода.";
        }
    }
}