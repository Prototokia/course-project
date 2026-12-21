using CourseProjectCS.Combat;
using CourseProjectCS.Entities;
using System.Collections.Generic;

namespace CourseProjectCS.Cards {
    internal sealed class ManaRayCard : BaseCard, IDamageDealer {
        private const int ManaCost = 1;
        private const int InitialValue = 5;
        private const int UpgradeBonus = 3;

        public ManaRayCard() : base("Луч маны", "Наносит 5 урона", CardType.Attack, ManaCost, InitialValue) {}

        protected override bool ApplyEffect(Player player, IReadOnlyList<ITarget> targets) {
            if (targets.Count != 1) {
                return false;
            }

            var target = targets[0];

            if (target is null) {
                return false;
            }

            ((IDamageDealer)this).DealDamage(player, target, Value);

            return true;
        }

        protected override bool ApplyUpgrade() {
            Value += UpgradeBonus;
            TextAbility = $"Наносит {Value} урона";

            return true;
        }

        public override BaseCard Clone() {
            return (ManaRayCard)MemberwiseClone();
        }

        public override string Describe() {
            return base.Describe()
                + $"\nЭффект: наносит {Value} урона.";

        }

        public override bool RequiresTargetSelection => true;
    }
}