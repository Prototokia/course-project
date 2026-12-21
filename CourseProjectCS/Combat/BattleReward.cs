using CourseProjectCS.Cards;
using CourseProjectCS.Entities;
using System;

namespace CourseProjectCS.Combat {
    internal sealed class BattleReward {
        private const int MinCoins = 15;
        private const int MaxCoins = 25;
        private const int CardOptionsCount = 3;

        private readonly IReadOnlyList<BaseCard> _cardOptions;

        private bool _isClaimed;

        public int Coins { get; }
        public IReadOnlyList<BaseCard> CardOptions => _cardOptions;
        public bool IsClaimed => _isClaimed;

        private BattleReward(
            int coins,
            IReadOnlyList<BaseCard> cardOptions) {

            Coins = coins;
            _cardOptions = cardOptions;
        }

        public static BattleReward? Generate(CombatController controller) {
            ArgumentNullException.ThrowIfNull(controller);

            if (controller.State != CombatState.PlayerVictory) {
                return null;
            }

            var coins = Random.Shared.Next(MinCoins, MaxCoins + 1);

            var cardOptions = CardFactory.CreateRandomSelection(CardOptionsCount);

            return new BattleReward(coins, cardOptions);
        }

        public bool ChooseCard(Player player, int cardIndex) {
            ArgumentNullException.ThrowIfNull(player);

            if (_isClaimed || cardIndex < 0 || cardIndex >= _cardOptions.Count) {
                return false;
            }

            player.GainCoins(Coins);
            player.AddCardToDeck(_cardOptions[cardIndex]);

            _isClaimed = true;

            return true;
        }
    }
}