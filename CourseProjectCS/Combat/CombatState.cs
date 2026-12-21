using System;
using System.Collections.Generic;
using System.Text;

namespace CourseProjectCS.Combat {
    internal enum CombatState {
        NotStarted,
        PlayerTurn,
        EnemyTurn,
        PlayerVictory,
        PlayerDefeat
    }
}
