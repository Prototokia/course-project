using CourseProjectCS.Combat;
using CourseProjectCS.Entities;
using System.Collections.Generic;

namespace CourseProjectCS.Cards {
    internal sealed class FireballCard : BaseCard, IDamageDealer {
        private const int ManaCost = 2;
        private const int InitialValue = 12;
        private const int UpgradeBonus = 5;

        public FireballCard() : base("Огненный шар", "Наносит 12 урона", CardType.Attack, ManaCost, InitialValue) {}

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
            return (FireballCard)MemberwiseClone();
        }

        public override string Describe() {
            return base.Describe()
                + $"\nЭффект: наносит {Value} урона.";
        }

        public override bool RequiresTargetSelection => true;
    }
}