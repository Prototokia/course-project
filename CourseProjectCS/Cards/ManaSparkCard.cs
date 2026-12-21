using CourseProjectCS.Combat;
using CourseProjectCS.Entities;
using System.Collections.Generic;

namespace CourseProjectCS.Cards {
    internal sealed class ManaSparkCard : BaseCard {
        private const int ManaCost = 0;
        private const int InitialValue = 1;
        private const int UpgradeBonus = 1;

        public ManaSparkCard() : base("Искра маны", "Получить 1 ману в этом ходу", CardType.Skill, ManaCost, InitialValue) {}

        protected override bool ApplyEffect(Player player, IReadOnlyList<ITarget> targets) {
            player.GainMana(Value);

            return true;
        }

        protected override bool ApplyUpgrade() {
            Value += UpgradeBonus;
            TextAbility = $"Получить {Value} маны в этом ходу";

            return true;
        }

        public override BaseCard Clone() {
            return (ManaSparkCard)MemberwiseClone();
        }

        public override string Describe() {
            return base.Describe()
                + $"\nЭффект: даёт {Value} маны в этом ходу.";
        }
    }
}
