using CourseProjectCS.Entities;

namespace CourseProjectCS.Combat.Effects {
    internal sealed class DrawCardPerTurnEffect : BaseEffect {
        private readonly int _cardsToDraw;

        public DrawCardPerTurnEffect(int cardsToDraw) : base("Добор карт", EffectDurationType.UntilCombatEnd, 0) {

            ArgumentOutOfRangeException.ThrowIfNegativeOrZero(cardsToDraw);

            _cardsToDraw = cardsToDraw;
        }

        public override void Apply(EffectContext context) {
            if (context.Trigger != EffectTrigger.TurnStart) 
                return;
            

            if (context.Receiver is not Player player) 
                throw new InvalidOperationException("Этот эффект требует игркоа.");
            

            for (var i = 0; i < _cardsToDraw; i++) {
                if (!player.DrawCard()) {
                    break;
                }
            }
        }

        public override string Describe() {
            var cardWord = _cardsToDraw == 1 ? "карты" : "карт";

            return $"Добор {_cardsToDraw} {cardWord} каждый ход";
        }
    }
}
