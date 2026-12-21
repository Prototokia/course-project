using CourseProjectCS.Combat;
using CourseProjectCS.Entities;
using System.Collections.Generic;

namespace CourseProjectCS.Cards {
    internal sealed class FireStormCard : BaseCard, IDamageDealer {
        private const int ManaCost = 2;
        private const int InitialValue = 12;
        private const int UpgradeBonus = 3;

        public FireStormCard() : base("Огненный шторм", "Наносит 12 урона всем противникам", CardType.Attack, ManaCost, InitialValue) {}

        protected override bool ApplyEffect(Player player, IReadOnlyList<ITarget> targets) {
            if (targets.Count == 0) {
                return false;
            }

            var hasValidTarget = false;

            foreach (var target in targets) {
                if (target is not null) {
                    hasValidTarget = true;
                    break;
                }
            }

            if (!hasValidTarget) {
                return false;
            }

            foreach (var target in targets) {
                if (target is null) {
                    continue;
                }

                ((IDamageDealer)this).DealDamage(player, target, Value);
            }

            return true;
        }

        protected override bool ApplyUpgrade() {
            Value += UpgradeBonus;
            TextAbility = $"Наносит {Value} урона всем противникам";

            return true;
        }

        public override BaseCard Clone() {
            return (FireStormCard)MemberwiseClone();
        }

        public override string Describe() {
            return base.Describe()
                + $"\nЭффект: наносит {Value} урона всем противникам.";
        }
    }
}
