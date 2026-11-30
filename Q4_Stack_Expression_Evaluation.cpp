/*
 * Q4. Implement Stack as an ADT and use it to evaluate a prefix/postfix expression.
 *
 * Enter expressions with spaces between tokens, e.g.
 *     postfix: 6 2 3 + - 3 8 2 / + *      (= 7)
 *     prefix : - * 2 3 / 8 4               (= 4)
 * Operators supported: + - * / ^
 */
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <cstdlib>
using namespace std;

// Stack ADT implemented with a singly linked list (top = head).
template <typename T>
class Stack {
    struct Node {
        T data;
        Node* next;
    };
    Node* topNode;
    int count;

public:
    Stack() : topNode(NULL), count(0) {}
    ~Stack() { while (!empty()) pop(); }

    bool empty() const { return topNode == NULL; }
    int size() const { return count; }

    void push(const T& x) {
        topNode = new Node{x, topNode};
        count++;
    }
    T pop() {
        if (empty()) throw string("Stack underflow");
        Node* t = topNode;
        T x = t->data;
        topNode = t->next;
        delete t;
        count--;
        return x;
    }
    T top() const {
        if (empty()) throw string("Stack is empty");
        return topNode->data;
    }
};

bool isOperator(const string& t) {
    return t == "+" || t == "-" || t == "*" || t == "/" || t == "^";
}

double apply(double a, double b, const string& op) {
    if (op == "+") return a + b;
    if (op == "-") return a - b;
    if (op == "*") return a * b;
    if (op == "/") {
        if (b == 0) throw string("Division by zero");
        return a / b;
    }
    double r = 1;                       // op == "^", integer powers
    for (int i = 0; i < (int)b; i++) r *= a;
    return r;
}

vector<string> tokenize(const string& s) {
    vector<string> tokens;
    stringstream ss(s);
    string t;
    while (ss >> t) tokens.push_back(t);
    return tokens;
}

// Postfix: scan left to right; the first value popped is the RIGHT operand.
double evaluatePostfix(const string& expr) {
    Stack<double> st;
    vector<string> tokens = tokenize(expr);
    for (size_t i = 0; i < tokens.size(); i++) {
        const string& t = tokens[i];
        if (isOperator(t)) {
            double b = st.pop();
            double a = st.pop();
            st.push(apply(a, b, t));
        } else {
            st.push(atof(t.c_str()));
        }
    }
    double result = st.pop();
    if (!st.empty()) throw string("Invalid expression");
    return result;
}

// Prefix: scan right to left; the first value popped is the LEFT operand.
double evaluatePrefix(const string& expr) {
    Stack<double> st;
    vector<string> tokens = tokenize(expr);
    for (int i = (int)tokens.size() - 1; i >= 0; i--) {
        const string& t = tokens[i];
        if (isOperator(t)) {
            double a = st.pop();
            double b = st.pop();
            st.push(apply(a, b, t));
        } else {
            st.push(atof(t.c_str()));
        }
    }
    double result = st.pop();
    if (!st.empty()) throw string("Invalid expression");
    return result;
}

int main() {
    int choice;
    string expr;
    do {
        cout << "\n--- Stack: Expression Evaluation ---\n"
             << "1. Evaluate postfix expression\n2. Evaluate prefix expression\n0. Exit\nEnter choice: ";
        if (!(cin >> choice)) break;
        cin.ignore(1000, '\n');
        if (choice == 1 || choice == 2) {
            cout << "Enter expression (tokens separated by spaces): ";
            getline(cin, expr);
            try {
                double r = (choice == 1) ? evaluatePostfix(expr) : evaluatePrefix(expr);
                cout << "Result = " << r << "\n";
            } catch (const string& e) {
                cout << "Error: " << (e == "Stack underflow" ? "Invalid expression" : e) << "\n";
            }
        } else if (choice != 0) {
            cout << "Invalid choice\n";
        }
    } while (choice != 0);
    return 0;
}
