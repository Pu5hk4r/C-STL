#include <iostream>
#include <stack>
#include <vector>
#include <list>
#include <deque>
#include <string>
#include <sstream>

// Custom struct for DSA example
struct Point {
    int x, y;
    Point(int x_, int y_) : x(x_), y(y_) {}
    bool operator==(const Point& other) const { return x == other.x && y == other.y; }
};

// Utility function to print stack (non-destructive, for demo purposes)
template<typename T, typename Container>
void printStack(std::stack<T, Container> s, const std::string& label = "Stack") {
    std::cout << label << ": ";
    std::vector<T> temp;
    while (!s.empty()) {
        temp.push_back(s.top());
        s.pop();
    }
    // Print in reverse order to show top to bottom
    for (auto it = temp.rbegin(); it != temp.rend(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;
}

// Overload for Point type
template<typename Container>
void printStack(std::stack<Point, Container> s, const std::string& label = "Stack") {
    std::cout << label << ": ";
    std::vector<Point> temp;
    while (!s.empty()) {
        temp.push_back(s.top());
        s.pop();
    }
    for (auto it = temp.rbegin(); it != temp.rend(); ++it) {
        std::cout << "(" << it->x << "," << it->y << ") ";
    }
    std::cout << std::endl;
}

// DSA Example 1: Reverse a sequence using stack
template<typename T, typename Container>
std::vector<T> reverseSequence(const std::vector<T>& input) {
    std::stack<T, Container> s;
    for (const auto& x : input) {
        s.push(x);
    }
    std::vector<T> result;
    while (!s.empty()) {
        result.push_back(s.top());
        s.pop();
    }
    return result;
}

// DSA Example 2: Evaluate postfix expression
int evaluatePostfix(const std::string& expression) {
    std::stack<int, std::deque<int>> s;
    std::stringstream ss(expression);
    std::string token;
    
    while (ss >> token) {
        if (token == "+" || token == "-" || token == "*" || token == "/") {
            int b = s.top(); s.pop();
            int a = s.top(); s.pop();
            if (token == "+") s.push(a + b);
            else if (token == "-") s.push(a - b);
            else if (token == "*") s.push(a * b);
            else if (token == "/") s.push(a / b);
        } else {
            s.push(std::stoi(token));
        }
    }
    return s.top();
}

// DSA Example 3: Check balanced parentheses
bool isBalancedParentheses(const std::string& expr) {
    std::stack<char, std::list<char>> s;
    for (char c : expr) {
        if (c == '(' || c == '{' || c == '[') {
            s.push(c);
        } else if (c == ')' || c == '}' || c == ']') {
            if (s.empty()) return false;
            char top = s.top();
            s.pop();
            if ((c == ')' && top != '(') ||
                (c == '}' && top != '{') ||
                (c == ']' && top != '[')) {
                return false;
            }
        }
    }
    return s.empty();
}

int main() {
    // 1. Basic Stack Operations (Different Types and Containers)
    std::cout << "=== Basic Stack Operations ===" << std::endl;

    // Stack of integers (default: deque)
    std::stack<int> s1;
    s1.push(10);
    s1.push(20);
    s1.emplace(30); // Construct in-place
    printStack(s1, "s1 (int, deque)");
    std::cout << "s1 top: " << s1.top() << ", size: " << s1.size() << ", empty: " << (s1.empty() ? "true" : "false") << std::endl;
    s1.pop();
    printStack(s1, "s1 after pop");

    // Stack of strings (using vector)
    std::stack<std::string, std::vector<std::string>> s2;
    s2.push("Alice");
    s2.emplace("Bob");
    printStack(s2, "s2 (string, vector)");
    std::cout << "s2 top: " << s2.top() << std::endl;

    // Stack of custom struct Point (using list)
    std::stack<Point, std::list<Point>> s3;
    s3.emplace(1, 2); // Construct Point(1, 2) in-place
    s3.emplace(3, 4);
    printStack(s3, "s3 (Point, list)");

    // 2. Comparison Operations
    std::cout << "\n=== Comparison Operations ===" << std::endl;
    std::stack<int, std::deque<int>> s4;
    s4.push(1); s4.push(2);
    std::stack<int, std::deque<int>> s5;
    s5.push(1); s5.push(2);
    std::cout << "s4 == s5: " << (s4 == s5 ? "true" : "false") << std::endl;
    s5.push(3);
    std::cout << "s4 < s5: " << (s4 < s5 ? "true" : "false") << std::endl;

    // 3. DSA Example: Reverse a Sequence
    std::cout << "\n=== Reverse Sequence ===" << std::endl;
    std::vector<int> input = {1, 2, 3, 4, 5};
    std::cout << "Input: ";
    for (const auto& x : input) std::cout << x << " ";
    std::cout << std::endl;
    
    auto reversed = reverseSequence<int, std::deque<int>>(input);
    std::cout << "Reversed (using deque): ";
    for (const auto& x : reversed) std::cout << x << " ";
    std::cout << std::endl;

    auto reversed_vector = reverseSequence<int, std::vector<int>>(input);
    std::cout << "Reversed (using vector): ";
    for (const auto& x : reversed_vector) std::cout << x << " ";
    std::cout << std::endl;

    // 4. DSA Example: Postfix Expression Evaluation
    std::cout << "\n=== Postfix Expression Evaluation ===" << std::endl;
    std::string postfix = "5 3 + 2 *"; // (5 + 3) * 2 = 16
    int result = evaluatePostfix(postfix);
    std::cout << "Postfix '" << postfix << "' evaluates to: " << result << std::endl;

    // 5. DSA Example: Balanced Parentheses
    std::cout << "\n=== Balanced Parentheses ===" << std::endl;
    std::string expr1 = "{[()]}";
    std::string expr2 = "{[}";
    std::cout << "Expression '" << expr1 << "' is balanced: " << (isBalancedParentheses(expr1) ? "true" : "false") << std::endl;
    std::cout << "Expression '" << expr2 << "' is balanced: " << (isBalancedParentheses(expr2) ? "true" : "false") << std::endl;

    return 0;
}