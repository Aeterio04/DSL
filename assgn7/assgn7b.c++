#include <iostream>
#include <string>
#include <cctype> // For isdigit() and isalnum()
#include <cmath>

using namespace std;

// Stack class for characters
class Stack {
private:
    char* instack;
    int top;
    int capacity;
public:
    Stack(int n) {
        instack = new char[n];
        capacity = n;
        top = -1;
    }
    ~Stack() {
        delete[] instack;
    }
    void push(char inp) {
        if (top >= capacity - 1) {
            cout << "Stack overflow!" << endl;
            return;
        }
        instack[++top] = inp;
    }
    char pop() {
        if (top < 0) {
            return '\0';
        }
        return instack[top--];
    }
    char peek() {
        if (top < 0) {
            return '\0';
        }
        return instack[top];
    }
    bool isempty() {
        return (top == -1);
    }
};

class IntStack {
private:
    int* instack;
    int top;
    int capacity;
public:
    IntStack(int n) {
        instack = new int[n];
        capacity = n;
        top = -1;
    }
    ~IntStack() {
        delete[] instack;
    }
    void push(int inp) {
        if (top >= capacity - 1) {
            cout << "Stack overflow!" << endl;
            return;
        }
        instack[++top] = inp;
    }
    int pop() {
        if (top < 0) {
            return 0; // Or throw an exception for underflow
        }
        return instack[top--];
    }
    bool isempty() {
        return (top == -1);
    }
};

class expression {
private:
    string infix;
    string postfix;
    int len;
public:
    expression() {
        cout << "enter your expression (: \n";
        cin >> infix;
        len = infix.length();
    }
    
    int priority(char op) {
        if (op == '+' || op == '-') return 1;
        if (op == '*' || op == '/') return 2;
        if (op == '^') return 3;
        return 0;
    }

    void convert_to_postfix() {
        Stack op_stack(len);
        postfix = "";
        for (int i = 0; i < len; i++) {
            char current_char = infix[i];

            if (isalnum(current_char)) {
                postfix += current_char;
            } else if (current_char == '(') {
                op_stack.push(current_char);
            } else if (current_char == ')') {
                while (!op_stack.isempty() && op_stack.peek() != '(') {
                    postfix += op_stack.pop();
                }
                if (!op_stack.isempty()) {
                    op_stack.pop(); // Pop the '('
                }
            } else { // Operator
                while (!op_stack.isempty() && priority(op_stack.peek()) >= priority(current_char)) {
                    postfix += op_stack.pop();
                }
                op_stack.push(current_char);
            }
        }
        while (!op_stack.isempty()) {
            postfix += op_stack.pop();
        }
    }
    
    void givepostfix() {
        cout << "Postfix expression: " << postfix << endl;
    }

    int calculate() {
        IntStack eval_stack(len);
        for (int i = 0; i < postfix.length(); i++) {
            char current_char = postfix[i];
            
            if (isdigit(current_char)) {
                eval_stack.push(current_char - '0'); // Convert char '0'-'9' to int 0-9
            } else { // Operator
                int val1 = eval_stack.pop();
                int val2 = eval_stack.pop();
                int result = 0;

                switch (current_char) {
                    case '+': result = val2 + val1; break;
                    case '-': result = val2 - val1; break;
                    case '*': result = val2 * val1; break;
                    case '/': result = val2 / val1; break;
                    case '^': result = static_cast<int>(pow(val2, val1)); break;
                }
                eval_stack.push(result);
            }
        }
        return eval_stack.pop();
    }
};

int main() {
    expression e1;
    e1.convert_to_postfix();
    e1.givepostfix();
    cout << "Result: " << e1.calculate() << endl;
    return 0;
}
