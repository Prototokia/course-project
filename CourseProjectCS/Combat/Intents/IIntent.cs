using CourseProjectCS.Entities.Enemies;
using System;
using System.Collections.Generic;
using System.Text;

namespace CourseProjectCS.Combat.Intents {
    internal interface IIntent {
        void Execute(Enemy enemy, ITarget target);

        string Description {  get; }
    }
}
