using CourseProjectCS.Combat;
using CourseProjectCS.Combat.Effects;
using CourseProjectCS.Entities;
using System.Collections.Generic;

namespace CourseProjectCS.Cards {
    internal sealed class DoomStarsCard : BaseCard, IDamageDealer {
        private const int ManaCost = 2;
        private const int InitialValue = 20;
        private const int UpgradeBonus = 5;
        private const int SelfDamage = 5;

        public DoomStarsCard() : base("Гибельные звезды", "Наносит 20 урона противнику и 5 урона себе", CardType.Attack, ManaCost, InitialValue) {}

        protected override bool ApplyEffect(Player player, IReadOnlyList<ITarget> targets) {
            if (targets.Count != 1 || targets[0] is null) {
                return false;
            }

            ((IDamageDealer)this).DealDamage(player, targets[0], Value);

            var selfDamageContext = new EffectContext(EffectTrigger.IncomingDamage, player, SelfDamage);

            player.ApplyEffects(selfDamageContext);
            player.TakeDamage(selfDamageContext.Amount);

            return true;
        }

        protected override bool ApplyUpgrade() {
            Value += UpgradeBonus;
            TextAbility = $"Наносит {Value} урона противнику и {SelfDamage} урона себе";

            return true;
        }

        public override BaseCard Clone() {
            return (DoomStarsCard)MemberwiseClone();
        }

        public override string Describe() {
            return base.Describe()
                + $"\nЭффект: наносит {Value} урона противнику и {SelfDamage} урона себе.";
        }

        public override bool RequiresTargetSelection => true;
    }
}