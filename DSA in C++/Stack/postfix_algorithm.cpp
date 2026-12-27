#include <iostream>
#include <limits>
#include <sstream>
#include <stack>
#include <stdexcept>
#include <string>
using namespace std;

// Space-separated integers and operators. Example: "2 3 +" gives 5.
int evaluatePostfix(const string& expression) {
    stack<int> values;
    istringstream input(expression);
    string token;
    while (input >> token) {
        if (token != "+" && token != "-" && token != "*" && token != "/") {
            size_t consumed;
            int number = stoi(token, &consumed);
            if (consumed != token.size()) throw invalid_argument("Bad number");
            values.push(number);
            continue;
        }
        if (values.size() < 2) throw invalid_argument("Missing operand");
        // The right operand is on top. Use wider arithmetic before checking range.
        long long right = values.top();
        values.pop();
        long long left = values.top();
        values.pop();
        long long result;
        if (token == "+") result = left + right;
        else if (token == "-") result = left - right;
        else if (token == "*") result = left * right;
        else {
            if (right == 0) throw invalid_argument("Division by zero");
            result = left / right;
        }
        if (result < numeric_limits<int>::min() || result > numeric_limits<int>::max())
            throw overflow_error("Result outside int range");
        values.push(static_cast<int>(result));
    }
    if (values.size() != 1) throw invalid_argument("Expected one result");
    return values.top();
}

int main() {
    cout << evaluatePostfix("5 6 2 + * 12 4 / -") << endl; // 37
    return 0;
}
