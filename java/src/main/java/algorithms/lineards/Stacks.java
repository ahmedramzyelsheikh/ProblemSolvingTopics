package algorithms.lineards;

import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Deque;
import java.util.List;

public final class Stacks {

    private Stacks() {
    }

    public static boolean balancedBrackets(String s) {
        Deque<Character> stack = new ArrayDeque<>();
        for (char c : s.toCharArray()) {
            if (c == '(' || c == '[' || c == '{') {
                stack.push(c);
            } else if (c == ')' || c == ']' || c == '}') {
                char open = c == ')' ? '(' : c == ']' ? '[' : '{';
                if (stack.isEmpty() || stack.pop() != open) return false;
            }
        }
        return stack.isEmpty();
    }

    public static long[] nextGreaterIndex(long[] a) {
        long[] result = new long[a.length];
        Arrays.fill(result, -1);
        Deque<Integer> stack = new ArrayDeque<>();
        for (int i = 0; i < a.length; i++) {
            while (!stack.isEmpty() && a[stack.peek()] < a[i]) result[stack.pop()] = i;
            stack.push(i);
        }
        return result;
    }

    public static long largestRectangle(long[] heights) {
        Deque<Integer> stack = new ArrayDeque<>();
        long best = 0;
        for (int i = 0; i <= heights.length; i++) {
            long current = i == heights.length ? 0 : heights[i];
            while (!stack.isEmpty() && heights[stack.peek()] >= current) {
                long height = heights[stack.pop()];
                int left = stack.isEmpty() ? 0 : stack.peek() + 1;
                best = Math.max(best, height * (i - left));
            }
            stack.push(i);
        }
        return best;
    }

    public static long sumOfSubarrayMinimums(long[] a) {
        int n = a.length;
        long[] left = new long[n];
        long[] right = new long[n];
        Deque<Integer> stack = new ArrayDeque<>();
        for (int i = 0; i < n; i++) {
            while (!stack.isEmpty() && a[stack.peek()] > a[i]) stack.pop();
            left[i] = stack.isEmpty() ? i + 1 : i - stack.peek();
            stack.push(i);
        }
        stack.clear();
        for (int i = n - 1; i >= 0; i--) {
            while (!stack.isEmpty() && a[stack.peek()] >= a[i]) stack.pop();
            right[i] = stack.isEmpty() ? n - i : stack.peek() - i;
            stack.push(i);
        }
        long total = 0;
        for (int i = 0; i < n; i++) total += a[i] * left[i] * right[i];
        return total;
    }

    public static long evaluateRpn(List<String> tokens) {
        Deque<Long> stack = new ArrayDeque<>();
        for (String token : tokens) {
            switch (token) {
                case "+", "-", "*", "/" -> {
                    if (stack.size() < 2) throw new IllegalArgumentException("missing operand");
                    long b = stack.pop();
                    long a = stack.pop();
                    stack.push(switch (token) {
                        case "+" -> a + b;
                        case "-" -> a - b;
                        case "*" -> a * b;
                        default -> {
                            if (b == 0) throw new ArithmeticException("division by zero");
                            yield a / b;
                        }
                    });
                }
                default -> stack.push(Long.parseLong(token));
            }
        }
        if (stack.size() != 1) throw new IllegalArgumentException("malformed expression");
        return stack.pop();
    }

    private static int precedence(char op) {
        return op == '+' || op == '-' ? 1 : 2;
    }

    public static List<String> toPostfix(String infix) {
        List<String> output = new ArrayList<>();
        Deque<Character> operators = new ArrayDeque<>();
        boolean expectOperand = true;
        int i = 0;
        while (i < infix.length()) {
            char c = infix.charAt(i);
            if (Character.isWhitespace(c)) {
                i++;
            } else if (c >= '0' && c <= '9') {
                if (!expectOperand) throw new IllegalArgumentException("missing operator");
                int j = i;
                while (j < infix.length() && infix.charAt(j) >= '0' && infix.charAt(j) <= '9') j++;
                output.add(infix.substring(i, j));
                i = j;
                expectOperand = false;
            } else if (c == '(') {
                if (!expectOperand) throw new IllegalArgumentException("missing operator");
                operators.push(c);
                i++;
            } else if (c == ')') {
                if (expectOperand) throw new IllegalArgumentException("missing operand");
                while (!operators.isEmpty() && operators.peek() != '(') output.add(String.valueOf(operators.pop()));
                if (operators.isEmpty()) throw new IllegalArgumentException("unbalanced parentheses");
                operators.pop();
                i++;
            } else if (c == '+' || c == '-' || c == '*' || c == '/') {
                if (expectOperand) throw new IllegalArgumentException("missing operand");
                while (!operators.isEmpty() && operators.peek() != '(' && precedence(operators.peek()) >= precedence(c)) {
                    output.add(String.valueOf(operators.pop()));
                }
                operators.push(c);
                i++;
                expectOperand = true;
            } else {
                throw new IllegalArgumentException("unexpected character");
            }
        }
        if (expectOperand) throw new IllegalArgumentException("missing operand");
        while (!operators.isEmpty()) {
            char op = operators.pop();
            if (op == '(') throw new IllegalArgumentException("unbalanced parentheses");
            output.add(String.valueOf(op));
        }
        return output;
    }

    public static long evaluateInfix(String infix) {
        return evaluateRpn(toPostfix(infix));
    }

    public static final class MinStack {
        private final Deque<long[]> items = new ArrayDeque<>();

        public void push(long value) {
            long minimum = items.isEmpty() ? value : Math.min(value, items.peek()[1]);
            items.push(new long[] {value, minimum});
        }

        public long pop() {
            if (items.isEmpty()) throw new IllegalStateException("empty stack");
            return items.pop()[0];
        }

        public long top() {
            if (items.isEmpty()) throw new IllegalStateException("empty stack");
            return items.peek()[0];
        }

        public long min() {
            if (items.isEmpty()) throw new IllegalStateException("empty stack");
            return items.peek()[1];
        }

        public int size() {
            return items.size();
        }
    }
}
