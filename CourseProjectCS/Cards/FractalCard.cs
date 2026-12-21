using CourseProjectCS.Combat;
using CourseProjectCS.Combat.Effects;
using CourseProjectCS.Entities;
using System.Collections.Generic;

namespace CourseProjectCS.Cards {
    internal sealed class FractalCard : BaseCard {
        private const int ManaCost = 2;
        private const int InitialValue = 12;
        private const int UpgradeBonus = 3;
        private const int WeaknessDuration = 1;

        public FractalCard() : base("Фрактал", $"Получить {InitialValue} блока и наложить Ослабление на всех противников на {WeaknessDuration} ход", CardType.Skill, ManaCost, InitialValue) {}

        protected override bool ApplyEffect(Player player, IReadOnlyList<ITarget> targets) {
            player.GainBlock(Value);

            foreach (var target in targets) {
                if (target is not IEffectReceiver effectReceiver) {
                    continue;
                }

                effectReceiver.AddEffect(new WeaknessEffect(EffectDurationType.Turns, WeaknessDuration));
            }

            return true;
        }

        protected override bool ApplyUpgrade() {
            Value += UpgradeBonus;
            TextAbility =
                $"Получить {Value} блока и наложить Ослабление на всех противников на {WeaknessDuration} ход";

            return true;
        }

        public override BaseCard Clone() {
            return (FractalCard)MemberwiseClone();
        }

        public override string Describe() {
            return base.Describe()
                + $"\nЭффект: даёт {Value} блока и накладывает Ослабление на всех противников на {WeaknessDuration} ход.";
        }
    }
}