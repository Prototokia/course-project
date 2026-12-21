using CourseProjectCS.Combat;
using CourseProjectCS.Entities;
using System.Collections.Generic;

namespace CourseProjectCS.Cards {
    internal sealed class CometCard : BaseCard, IDamageDealer {
        private const int ManaCost = 3;
        private const int InitialValue = 33;
        private const int UpgradeBonus = 7;

        public CometCard() : base("Комета", "Наносит 33 урона", CardType.Attack, ManaCost, InitialValue) {}

        protected override bool ApplyEffect(Player player, IReadOnlyList<ITarget> targets) {
            if (targets.Count != 1 || targets[0] is null) {
                return false;
            }

            ((IDamageDealer)this).DealDamage(player, targets[0], Value);

            return true;
        }

        protected override bool ApplyUpgrade() {
            Value += UpgradeBonus;
            TextAbility = $"Наносит {Value} урона";

            return true;
        }

        public override BaseCard Clone() {
            return (CometCard)MemberwiseClone();
        }

        public override string Describe() {
            return base.Describe()
                + $"\nЭффект: наносит {Value} урона.";
        }

        public override bool RequiresTargetSelection => true;
    }
}
