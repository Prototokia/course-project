using CourseProjectCS.Combat;
using CourseProjectCS.Entities;
using System.Collections.Generic;

namespace CourseProjectCS.Cards {
    internal sealed class HealingCard : BaseCard {
        private const int ManaCost = 1;
        private const int InitialValue = 10;
        private const int UpgradeBonus = 5;

        public HealingCard() : base("Исцеление", $"Восстановить {InitialValue} здоровья", CardType.Talent, ManaCost, InitialValue) {}

        protected override bool ApplyEffect(Player player, IReadOnlyList<ITarget> targets) {
            player.Heal(Value);

            return true;
        }

        protected override bool ApplyUpgrade() {
            Value += UpgradeBonus;
            TextAbility = $"Восстановить {Value} здоровья";

            return true;
        }

        public override BaseCard Clone() {
            return (HealingCard)MemberwiseClone();
        }

        public override string Describe() {
            return base.Describe()
                + $"\nЭффект: восстанавливает {Value} здоровья.";
        }
    }
}