#include <iostream>
#include <string>

using namespace std;

// Corrected Stack class with proper methods and memory management
class Stack {
private:
    char* instack;
    int top; // Points to the top element of the stack
    int capacity;
public:
    Stack(int n) {
        instack = new char[n];
        capacity = n;
        top = -1; // -1 indicates an empty stack
    }

    ~Stack() {
        delete[] instack;
    }

    void push(char inp) {
        if (top >= capacity - 1) {
            // Stack overflow check
            cout << "Stack overflow!" << endl;
            return;
        }
        instack[++top] = inp;
    }

    char pop() {
        if (top < 0) {
            // Stack underflow check
            return '\0'; // Return a null character to indicate underflow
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

    void display() {
        cout << "Stack contents: ";
        for (int i = 0; i <= top; i++) {
            cout << instack[i];
        }
        cout << endl;
    }
};

class paranthesis_checker {
private:
    string text;
    Stack bracket_stack;
    int len;
public:
    paranthesis_checker(string s) : bracket_stack(s.length()) {
        text = s;
        len = s.length(); // Correct way to get string length
    }

    bool isValid() {
        for (int i = 0; i < len; i++) {
            char current_char = text[i];
            
            if (current_char == '(' || current_char == '[' || current_char == '{') {
                bracket_stack.push(current_char);
            } else if (current_char == ')' || current_char == ']' || current_char == '}') {
                if (bracket_stack.isempty()) {
                    return false; // Closing bracket with no matching opening bracket
                }
                char last_open = bracket_stack.peek();
                if ((current_char == ')' && last_open == '(') ||
                    (current_char == ']' && last_open == '[') ||
                    (current_char == '}' && last_open == '{')) {
                    bracket_stack.pop();
                } else {
                    return false; // Mismatched brackets
                }
            }
        }
        // The string is valid only if the stack is empty at the end
        return bracket_stack.isempty();
    }
};

int main() {
    string inp;
    cout << "enter your string: ";
    cin >> inp;
    paranthesis_checker p1(inp);
    
    if (p1.isValid()) {
        cout << "The validity is true" << endl;
    } else {
        cout << "The validity is false" << endl;
    }
    
    return 0;
}
