using CourseProjectCS.Combat;
using CourseProjectCS.Entities;
using System.Collections.Generic;

namespace CourseProjectCS.Cards {
    internal sealed class SkillfulBarrierCard : BaseCard {
        private const int ManaCost = 2;
        private const int InitialValue = 8;
        private const int UpgradeBonus = 3;
        private const int CardsToDraw = 1;

        public SkillfulBarrierCard() : base("Искусный барьер", $"Получить {InitialValue} блока и добрать {CardsToDraw} карту", CardType.Skill, ManaCost, InitialValue) {}

        protected override bool ApplyEffect(Player player, IReadOnlyList<ITarget> targets) {
            player.GainBlock(Value);

            for (var i = 0; i < CardsToDraw; i++) {
                if (!player.DrawCard()) {
                    break;
                }
            }

            return true;
        }

        protected override bool ApplyUpgrade() {
            Value += UpgradeBonus;
            TextAbility = $"Получить {Value} блока и добрать {CardsToDraw} карту";

            return true;
        }

        public override BaseCard Clone() {
            return (SkillfulBarrierCard)MemberwiseClone();
        }

        public override string Describe() {
            return base.Describe()
                + $"\nЭффект: даёт {Value} блока и позволяет добрать {CardsToDraw} карту.";
        }
    }
}