using CourseProjectCS.Cards;
using CourseProjectCS.Combat.Effects;
using CourseProjectCS.Entities;
using CourseProjectCS.Entities.Enemies;
using System;
using System.Collections.Generic;

namespace CourseProjectCS.Combat {
    internal sealed class CombatController {
        private const int DefaultCardsPerTurn = 5;

        private readonly Player _player;
        private readonly IReadOnlyList<Enemy> _enemies;
        private readonly int _cardsPerTurn;

        private CombatState _state = CombatState.NotStarted;
        private bool _playerCanAct = true;

        public CombatState State => _state;
        public bool CanPlayerAct => _playerCanAct;

        public bool IsCombatFinished =>
            _state is CombatState.PlayerVictory or CombatState.PlayerDefeat;

        public CombatController(Player player, IReadOnlyList<Enemy> enemies, int cardsPerTurn = DefaultCardsPerTurn) {
            ArgumentNullException.ThrowIfNull(player);
            ArgumentNullException.ThrowIfNull(enemies);
            ArgumentOutOfRangeException.ThrowIfNegative(cardsPerTurn);

            for (var i = 0; i < enemies.Count; i++) {
                if (enemies[i] is null) {
                    throw new ArgumentException("Коллекция противников не может содержать null.", nameof(enemies));
                }
            }

            _player = player;
            _enemies = enemies;
            _cardsPerTurn = cardsPerTurn;
        }

        private void UpdateCombatState() {
            if (IsCombatFinished) {
                return;
            }

            if (_player.CurrentHealth <= 0) {
                FinishCombat(CombatState.PlayerDefeat);
                return;
            }

            var hasAliveEnemy = false;

            foreach (var enemy in _enemies) {
                if (enemy.CurrentHealth > 0) {
                    hasAliveEnemy = true;
                    break;
                }
            }

            if (!hasAliveEnemy) {
                FinishCombat(CombatState.PlayerVictory);
            }
        }

        private void ClearCombatEffects() {
            _player.RemoveExpiredEffects(true);

            foreach (var enemy in _enemies) {
                enemy.RemoveExpiredEffects(true);
            }
        }

        public void CheckCombatResult() {
            if (_state == CombatState.NotStarted) {
                return;
            }

            UpdateCombatState();
        }

        public void StartCombat() {
            if (_state != CombatState.NotStarted) {
                throw new InvalidOperationException("Бой уже был начат.");
            }

            UpdateCombatState();

            if (IsCombatFinished) {
                return;
            }

            _player.PrepareForCombat();
            _player.StartTurn(_cardsPerTurn);

            _state = CombatState.PlayerTurn;

            var startContext = new EffectContext(EffectTrigger.TurnStart, _player);

            _player.ApplyEffects(startContext);

            var actionContext = new EffectContext(EffectTrigger.ActionCheck, _player);

            _player.ApplyEffects(actionContext);

            _playerCanAct = actionContext.CanAct;

            UpdateCombatState();
        }

        public void RunEnemyPhase() {
            if (_state != CombatState.PlayerTurn) {
                throw new InvalidOperationException("Сейчас не ход игрока.");
            }

            _player.EndTurn();

            var playerEndContext = new EffectContext( EffectTrigger.TurnEnd, _player);

            _player.ApplyEffects(playerEndContext);
            _player.RemoveExpiredEffects();

            UpdateCombatState();

            if (IsCombatFinished) {
                return;
            }

            _state = CombatState.EnemyTurn;
            _playerCanAct = false;

            foreach (var enemy in _enemies) {
                if (enemy.CurrentHealth <= 0) {
                    continue;
                }

                enemy.ResetBlock();

                var enemyStartContext = new EffectContext(EffectTrigger.TurnStart, enemy);

                enemy.ApplyEffects(enemyStartContext);

                if (enemy.CurrentHealth <= 0) {
                    UpdateCombatState();

                    if (IsCombatFinished) {
                        return;
                    }

                    continue;
                }

                var actionContext = new EffectContext(EffectTrigger.ActionCheck, enemy);

                enemy.ApplyEffects(actionContext);

                if (actionContext.CanAct) {
                    enemy.PerformTurn(_player);

                    UpdateCombatState();

                    if (IsCombatFinished) {
                        return;
                    }
                }

                var enemyEndContext = new EffectContext(EffectTrigger.TurnEnd, enemy);

                enemy.ApplyEffects(enemyEndContext);
                enemy.RemoveExpiredEffects();

                UpdateCombatState();

                if (IsCombatFinished) {
                    return;
                }
            }

            _player.StartTurn(_cardsPerTurn);

            _state = CombatState.PlayerTurn;

            var playerStartContext = new EffectContext(EffectTrigger.TurnStart, _player);

            _player.ApplyEffects(playerStartContext);

            var playerActionContext = new EffectContext(EffectTrigger.ActionCheck, _player);

            _player.ApplyEffects(playerActionContext);

            _playerCanAct = playerActionContext.CanAct;

            UpdateCombatState();
        }

        public void FinishCombat(CombatState result) {
            if (IsCombatFinished) {
                return;
            }

            if (result != CombatState.PlayerVictory && result != CombatState.PlayerDefeat) {

                throw new ArgumentOutOfRangeException(nameof(result), "Недопустимый результат боя.");
            }

            _state = result;

            ClearCombatEffects();
        }

        public bool TryPlayCard(int cardIndex, IReadOnlyList<ITarget> targets) {
            ArgumentNullException.ThrowIfNull(targets);

            if (_state != CombatState.PlayerTurn || !_playerCanAct) {
                return false;
            }

            if (!_player.PlayCard(cardIndex, targets)) {
                return false;
            }

            UpdateCombatState();

            return true;
        }

        public bool TryPlayCard(int cardIndex, int? targetIndex) {
            if (targetIndex.HasValue) {
                var index = targetIndex.Value;

                if (index < 0 || index >= _enemies.Count) {
                    return false;
                }

                var enemy = _enemies[index];

                if (enemy.CurrentHealth <= 0) {
                    return false;
                }

                ITarget[] targets = [enemy];

                return TryPlayCard(cardIndex, targets);
            }

            var allTargets = new List<ITarget>();

            foreach (var enemy in _enemies) {
                if (enemy.CurrentHealth > 0) {
                    allTargets.Add(enemy);
                }
            }

            return TryPlayCard(cardIndex, allTargets);
        }
    }
}