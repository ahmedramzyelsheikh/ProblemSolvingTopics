#pragma once

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <stdexcept>
#include <string>
#include <vector>

namespace ps::linear_ds {

inline bool balanced_brackets(const std::string& s) {
    std::vector<char> stack;
    for (char c : s) {
        if (c == '(' || c == '[' || c == '{') {
            stack.push_back(c);
        } else if (c == ')' || c == ']' || c == '}') {
            const char open = c == ')' ? '(' : c == ']' ? '[' : '{';
            if (stack.empty() || stack.back() != open) return false;
            stack.pop_back();
        }
    }
    return stack.empty();
}

inline std::vector<long long> next_greater_index(const std::vector<long long>& a) {
    std::vector<long long> result(a.size(), -1);
    std::vector<std::size_t> stack;
    for (std::size_t i = 0; i < a.size(); ++i) {
        while (!stack.empty() && a[stack.back()] < a[i]) {
            result[stack.back()] = static_cast<long long>(i);
            stack.pop_back();
        }
        stack.push_back(i);
    }
    return result;
}

inline long long largest_rectangle(const std::vector<long long>& heights) {
    std::vector<std::size_t> stack;
    long long best = 0;
    for (std::size_t i = 0; i <= heights.size(); ++i) {
        const long long current = i == heights.size() ? 0 : heights[i];
        while (!stack.empty() && heights[stack.back()] >= current) {
            const long long height = heights[stack.back()];
            stack.pop_back();
            const std::size_t left = stack.empty() ? 0 : stack.back() + 1;
            best = std::max(best, height * static_cast<long long>(i - left));
        }
        stack.push_back(i);
    }
    return best;
}

inline long long sum_of_subarray_minimums(const std::vector<long long>& a) {
    const std::size_t n = a.size();
    std::vector<long long> left(n);
    std::vector<long long> right(n);
    std::vector<std::size_t> stack;
    for (std::size_t i = 0; i < n; ++i) {
        while (!stack.empty() && a[stack.back()] > a[i]) stack.pop_back();
        left[i] = static_cast<long long>(stack.empty() ? i + 1 : i - stack.back());
        stack.push_back(i);
    }
    stack.clear();
    for (std::size_t i = n; i-- > 0;) {
        while (!stack.empty() && a[stack.back()] >= a[i]) stack.pop_back();
        right[i] = static_cast<long long>(stack.empty() ? n - i : stack.back() - i);
        stack.push_back(i);
    }
    long long total = 0;
    for (std::size_t i = 0; i < n; ++i) total += a[i] * left[i] * right[i];
    return total;
}

inline long long evaluate_rpn(const std::vector<std::string>& tokens) {
    std::vector<long long> stack;
    for (const auto& token : tokens) {
        if (token == "+" || token == "-" || token == "*" || token == "/") {
            if (stack.size() < 2) throw std::invalid_argument("missing operand");
            const long long b = stack.back();
            stack.pop_back();
            const long long a = stack.back();
            stack.pop_back();
            if (token == "+") stack.push_back(a + b);
            else if (token == "-") stack.push_back(a - b);
            else if (token == "*") stack.push_back(a * b);
            else {
                if (b == 0) throw std::domain_error("division by zero");
                stack.push_back(a / b);
            }
        } else {
            std::size_t used = 0;
            const long long value = std::stoll(token, &used);
            if (used != token.size()) throw std::invalid_argument("bad token");
            stack.push_back(value);
        }
    }
    if (stack.size() != 1) throw std::invalid_argument("malformed expression");
    return stack.back();
}

inline std::vector<std::string> to_postfix(const std::string& infix) {
    const auto precedence = [](char op) { return op == '+' || op == '-' ? 1 : 2; };
    std::vector<std::string> output;
    std::vector<char> operators;
    bool expect_operand = true;
    for (std::size_t i = 0; i < infix.size();) {
        const char c = infix[i];
        if (std::isspace(static_cast<unsigned char>(c))) {
            ++i;
        } else if (std::isdigit(static_cast<unsigned char>(c))) {
            if (!expect_operand) throw std::invalid_argument("missing operator");
            std::size_t j = i;
            while (j < infix.size() && std::isdigit(static_cast<unsigned char>(infix[j]))) ++j;
            output.push_back(infix.substr(i, j - i));
            i = j;
            expect_operand = false;
        } else if (c == '(') {
            if (!expect_operand) throw std::invalid_argument("missing operator");
            operators.push_back(c);
            ++i;
        } else if (c == ')') {
            if (expect_operand) throw std::invalid_argument("missing operand");
            while (!operators.empty() && operators.back() != '(') {
                output.emplace_back(1, operators.back());
                operators.pop_back();
            }
            if (operators.empty()) throw std::invalid_argument("unbalanced parentheses");
            operators.pop_back();
            ++i;
        } else if (c == '+' || c == '-' || c == '*' || c == '/') {
            if (expect_operand) throw std::invalid_argument("missing operand");
            while (!operators.empty() && operators.back() != '(' && precedence(operators.back()) >= precedence(c)) {
                output.emplace_back(1, operators.back());
                operators.pop_back();
            }
            operators.push_back(c);
            ++i;
            expect_operand = true;
        } else {
            throw std::invalid_argument("unexpected character");
        }
    }
    if (expect_operand) throw std::invalid_argument("missing operand");
    while (!operators.empty()) {
        if (operators.back() == '(') throw std::invalid_argument("unbalanced parentheses");
        output.emplace_back(1, operators.back());
        operators.pop_back();
    }
    return output;
}

inline long long evaluate_infix(const std::string& infix) {
    return evaluate_rpn(to_postfix(infix));
}

class MinStack {
public:
    void push(long long value) {
        values_.push_back(value);
        minima_.push_back(minima_.empty() ? value : std::min(value, minima_.back()));
    }

    void pop() {
        if (values_.empty()) throw std::out_of_range("empty stack");
        values_.pop_back();
        minima_.pop_back();
    }

    long long top() const {
        if (values_.empty()) throw std::out_of_range("empty stack");
        return values_.back();
    }

    long long min() const {
        if (minima_.empty()) throw std::out_of_range("empty stack");
        return minima_.back();
    }

    std::size_t size() const { return values_.size(); }

private:
    std::vector<long long> values_;
    std::vector<long long> minima_;
};

}
