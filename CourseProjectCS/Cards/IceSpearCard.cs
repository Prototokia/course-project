using CourseProjectCS.Combat;
using CourseProjectCS.Combat.Effects;
using CourseProjectCS.Entities;
using System.Collections.Generic;

namespace CourseProjectCS.Cards {
    internal sealed class IceSpearCard : BaseCard, IDamageDealer {
        private const int ManaCost = 1;
        private const int InitialValue = 8;
        private const int UpgradeBonus = 3;
        private const int VulnerableDuration = 2;

        public IceSpearCard() : base("Ледяное копьё", $"Наносит {InitialValue} урона и накладывает Уязвимость на {VulnerableDuration} хода", CardType.Attack, ManaCost, InitialValue) {}

        protected override bool ApplyEffect(Player player, IReadOnlyList<ITarget> targets) {
            if (targets.Count != 1) {
                return false;
            }

            var target = targets[0];

            if (target is not IEffectReceiver effectReceiver) {
                return false;
            }

            ((IDamageDealer)this).DealDamage(player, target, Value);

            effectReceiver.AddEffect(new VulnerableEffect(EffectDurationType.Turns, VulnerableDuration));

            return true;
        }

        protected override bool ApplyUpgrade() {
            Value += UpgradeBonus;
            TextAbility =
                $"Наносит {Value} урона и накладывает Уязвимость на {VulnerableDuration} хода";

            return true;
        }

        public override BaseCard Clone() {
            return (IceSpearCard)MemberwiseClone();
        }

        public override string Describe() {
            return base.Describe()
                + $"\nЭффект: наносит {Value} урона и накладывает Уязвимость на {VulnerableDuration} хода.";
        }

        public override bool RequiresTargetSelection => true;
    }
}