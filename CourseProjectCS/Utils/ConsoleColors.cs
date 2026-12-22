namespace CourseProjectCS.Utils {
    internal static class ConsoleColors {
        public static void Write(string text, ConsoleColor color) {
            var previousColor = Console.ForegroundColor;

            try {
                Console.ForegroundColor = color;
                Console.Write(text);
            }
            finally {
                Console.ForegroundColor = previousColor;
            }
        }

        public static void WriteLine(string text, ConsoleColor color) {
            Write(text + Environment.NewLine, color);
        }

        public static void Clear() {
            Console.Clear();
        }
    }
}