using CourseProjectCS.Combat;
using CourseProjectCS.Entities;

namespace CourseProjectCS.Cards {
    internal sealed class BarrierCard : BaseCard {
        private const int ManaCost = 1;
        private const int InitialValue = 5;
        private const int UpgradeBonus = 3;

        public BarrierCard(): base("Барьер", "Получить 5 блока", CardType.Skill, ManaCost, InitialValue) {}

        protected override bool ApplyEffect(Player player, IReadOnlyList<ITarget> targets) {
            player.GainBlock(Value);
            return true;
        }

        protected override bool ApplyUpgrade() {
            Value += UpgradeBonus;
            TextAbility = $"Получить {Value} блока";

            return true;
        }

        public override BaseCard Clone() {
            return (BarrierCard)MemberwiseClone();
        }

        public override string Describe() {
            return Header()
                + $"\nСпособность: {TextAbility}"
                + $"\nЭффект: даёт {Value} блока.";
        }
    }
}