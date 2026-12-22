using System;

namespace CourseProjectCS.UI {
    internal static class ConsoleInput {
        public static string ReadLine() {
            var input = Console.ReadLine();

            if (input is null || input.Trim().Equals("q", StringComparison.OrdinalIgnoreCase)) {
                throw new QuitRequest();
            }

            return input;
        }

        public static bool TryReadInteger(out int value) {
            var input = ReadLine();
            return int.TryParse(input, out value);
        }
    }
}