namespace ProblemSolving.Algorithms.LinearDataStructures;

public static class Stacks
{
    public static bool BalancedBrackets(string s)
    {
        var stack = new Stack<char>();
        foreach (var c in s)
        {
            if (c is '(' or '[' or '{')
            {
                stack.Push(c);
            }
            else if (c is ')' or ']' or '}')
            {
                var open = c == ')' ? '(' : c == ']' ? '[' : '{';
                if (stack.Count == 0 || stack.Pop() != open) return false;
            }
        }
        return stack.Count == 0;
    }

    public static long[] NextGreaterIndex(IReadOnlyList<long> a)
    {
        var result = Enumerable.Repeat(-1L, a.Count).ToArray();
        var stack = new Stack<int>();
        for (var i = 0; i < a.Count; i++)
        {
            while (stack.Count > 0 && a[stack.Peek()] < a[i]) result[stack.Pop()] = i;
            stack.Push(i);
        }
        return result;
    }

    public static long LargestRectangle(IReadOnlyList<long> heights)
    {
        var stack = new Stack<int>();
        long best = 0;
        for (var i = 0; i <= heights.Count; i++)
        {
            var current = i == heights.Count ? 0 : heights[i];
            while (stack.Count > 0 && heights[stack.Peek()] >= current)
            {
                var height = heights[stack.Pop()];
                var left = stack.Count == 0 ? 0 : stack.Peek() + 1;
                best = Math.Max(best, height * (i - left));
            }
            stack.Push(i);
        }
        return best;
    }

    public static long SumOfSubarrayMinimums(IReadOnlyList<long> a)
    {
        var n = a.Count;
        var left = new long[n];
        var right = new long[n];
        var stack = new Stack<int>();
        for (var i = 0; i < n; i++)
        {
            while (stack.Count > 0 && a[stack.Peek()] > a[i]) stack.Pop();
            left[i] = stack.Count == 0 ? i + 1 : i - stack.Peek();
            stack.Push(i);
        }
        stack.Clear();
        for (var i = n - 1; i >= 0; i--)
        {
            while (stack.Count > 0 && a[stack.Peek()] >= a[i]) stack.Pop();
            right[i] = stack.Count == 0 ? n - i : stack.Peek() - i;
            stack.Push(i);
        }
        long total = 0;
        for (var i = 0; i < n; i++) total += a[i] * left[i] * right[i];
        return total;
    }

    public static long EvaluateRpn(IEnumerable<string> tokens)
    {
        var stack = new Stack<long>();
        foreach (var token in tokens)
        {
            if (token is "+" or "-" or "*" or "/")
            {
                if (stack.Count < 2) throw new ArgumentException("Missing operand.", nameof(tokens));
                var b = stack.Pop();
                var a = stack.Pop();
                stack.Push(token switch
                {
                    "+" => a + b,
                    "-" => a - b,
                    "*" => a * b,
                    _ => b == 0 ? throw new DivideByZeroException() : a / b,
                });
            }
            else
            {
                stack.Push(long.Parse(token, System.Globalization.CultureInfo.InvariantCulture));
            }
        }
        if (stack.Count != 1) throw new ArgumentException("Malformed expression.", nameof(tokens));
        return stack.Pop();
    }

    public static List<string> ToPostfix(string infix)
    {
        static int Precedence(char op) => op is '+' or '-' ? 1 : 2;
        var output = new List<string>();
        var operators = new Stack<char>();
        var expectOperand = true;
        var i = 0;
        while (i < infix.Length)
        {
            var c = infix[i];
            if (char.IsWhiteSpace(c))
            {
                i++;
            }
            else if (char.IsAsciiDigit(c))
            {
                if (!expectOperand) throw new FormatException("Missing operator.");
                var j = i;
                while (j < infix.Length && char.IsAsciiDigit(infix[j])) j++;
                output.Add(infix[i..j]);
                i = j;
                expectOperand = false;
            }
            else if (c == '(')
            {
                if (!expectOperand) throw new FormatException("Missing operator.");
                operators.Push(c);
                i++;
            }
            else if (c == ')')
            {
                if (expectOperand) throw new FormatException("Missing operand.");
                while (operators.Count > 0 && operators.Peek() != '(') output.Add(operators.Pop().ToString());
                if (operators.Count == 0) throw new FormatException("Unbalanced parentheses.");
                operators.Pop();
                i++;
            }
            else if (c is '+' or '-' or '*' or '/')
            {
                if (expectOperand) throw new FormatException("Missing operand.");
                while (operators.Count > 0 && operators.Peek() != '(' && Precedence(operators.Peek()) >= Precedence(c))
                    output.Add(operators.Pop().ToString());
                operators.Push(c);
                i++;
                expectOperand = true;
            }
            else
            {
                throw new FormatException("Unexpected character.");
            }
        }
        if (expectOperand) throw new FormatException("Missing operand.");
        while (operators.Count > 0)
        {
            var op = operators.Pop();
            if (op == '(') throw new FormatException("Unbalanced parentheses.");
            output.Add(op.ToString());
        }
        return output;
    }

    public static long EvaluateInfix(string infix) => EvaluateRpn(ToPostfix(infix));
}

public sealed class MinStack
{
    private readonly Stack<(long Value, long Min)> _items = new();

    public int Count => _items.Count;

    public void Push(long value) => _items.Push((value, _items.Count == 0 ? value : Math.Min(value, _items.Peek().Min)));

    public long Pop() => _items.Count == 0 ? throw new InvalidOperationException("Empty stack.") : _items.Pop().Value;

    public long Top => _items.Count == 0 ? throw new InvalidOperationException("Empty stack.") : _items.Peek().Value;

    public long Min => _items.Count == 0 ? throw new InvalidOperationException("Empty stack.") : _items.Peek().Min;
}
