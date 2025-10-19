#include <bits/stdc++.h>
using namespace std;

// Function to define operator precedence
int prec(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

// Function to perform arithmetic operation
double apply(double a, double b, char op) {
    if (op == '+') return a + b;
    if (op == '-') return a - b;
    if (op == '*') return a * b;
    if (op == '/') return a / b;
    return 0;
}

// Evaluate arithmetic expression using stacks (handles () and precedence)
double evaluate(string expr) {
    stack<double> values;
    stack<char> ops;

    for (int i = 0; i < expr.size(); i++) {
        char c = expr[i];

        // Skip spaces
        if (isspace(c)) continue;

        // If it's a number (may have multiple digits)
        if (isdigit(c)) {
            double val = 0;
            while (i < expr.size() && isdigit(expr[i])) {
                val = val * 10 + (expr[i] - '0');
                i++;
            }
            i--; // step back
            values.push(val);
        }

        // If '(' push to operator stack
        else if (c == '(') {
            ops.push(c);
        }

        // If ')', solve entire bracket
        else if (c == ')') {
            while (!ops.empty() && ops.top() != '(') {
                double b = values.top(); values.pop();
                double a = values.top(); values.pop();
                char op = ops.top(); ops.pop();
                values.push(apply(a, b, op));
            }
            ops.pop(); // remove '('
        }

        // If operator, apply previous ones of higher or equal precedence
        else if (c == '+' || c == '-' || c == '*' || c == '/') {
            while (!ops.empty() && prec(ops.top()) >= prec(c)) {
                double b = values.top(); values.pop();
                double a = values.top(); values.pop();
                char op = ops.top(); ops.pop();
                values.push(apply(a, b, op));
            }
            ops.push(c);
        }
    }

    // Apply remaining ops
    while (!ops.empty()) {
        double b = values.top(); values.pop();
        double a = values.top(); values.pop();
        char op = ops.top(); ops.pop();
        values.push(apply(a, b, op));
    }

    return values.top();
}

int main() {
    cout << "MyLang Arithmetic v0.1 — type 'exit' to quit\n";
    while (true) {
        cout << ">>> ";
        string expr;
        getline(cin, expr);
        if (expr == "exit") break;

        try {
            double result = evaluate(expr);
            cout << result << endl;
        } catch (...) {
            cout << "Error: invalid expression.\n";
        }
    }
}
