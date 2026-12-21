using CourseProjectCS.Combat;
using CourseProjectCS.Combat.Effects;
using CourseProjectCS.Entities;
using System.Collections.Generic;

namespace CourseProjectCS.Cards {
    internal sealed class CloneCard : BaseCard {
        private const int ManaCost = 3;
        private const int InitialValue = 1;
        private const int UpgradeCostReduction = 1;

        public CloneCard() : base("Клон", "Предотвращает следующий случай входящего урона", CardType.Talent, ManaCost, InitialValue) {}

        protected override bool ApplyEffect(Player player, IReadOnlyList<ITarget> targets) {
            player.AddEffect(new CloneEffect());
            return true;
        }

        protected override bool ApplyUpgrade() {
            Cost -= UpgradeCostReduction;
            return true;
        }

        public override BaseCard Clone() {
            return (CloneCard)MemberwiseClone();
        }

        public override string Describe() {
            return base.Describe()
                + "\nЭффект: предотвращает следующий случай входящего урона.";
        }
    }
}
