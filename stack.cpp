#include <iostream>
#include <cstring>
#include <algorithm>
using namespace std;

// =============== STACK IMPLEMENTATION USING LINKED LIST ===============

struct Node {
    char data;
    Node *next;
};

// Stack Top Pointer
Node *top = NULL;

// Push operation
void push(char x) {
    Node* newnode = new Node;
    newnode->data = x;
    newnode->next = top;
    top = newnode;
}

// Pop operation
char pop() {
    if (top == NULL)
        return '\0';
    char x = top->data;
    Node* temp = top;
    top = top->next;
    delete temp;
    return x;
}

// Check top element
char peek() {
    if (top == NULL)
        return '\0';
    return top->data;
}

// Check if stack is empty
int isEmpty() {
    return top == NULL;
}

// =============== INFIX to POSTFIX / PREFIX FUNCTIONS ===============

// Priority of operators
int precedence(char x) {
    if (x == '^') return 3;
    if (x == '*' || x == '/') return 2;
    if (x == '+' || x == '-') return 1;
    return 0;
}

// ✅ Convert Infix → Postfix
string infixToPostfix(string infix) {
    string postfix = "";

    for (int i = 0; i < infix.length(); i++) {
        char ch = infix[i];

        // If operand, add to output
        if (isalnum(ch))
            postfix += ch;

        // If '(', push to stack
        else if (ch == '(')
            push(ch);

        // If ')', pop until '('
        else if (ch == ')') {
            while (!isEmpty() && peek() != '(')
                postfix += pop();
            pop();  // remove '('
        }

        // Operator case
        else {
            while (!isEmpty() && precedence(peek()) >= precedence(ch))
                postfix += pop();
            push(ch);
        }
    }

    // Pop remaining operators
    while (!isEmpty())
        postfix += pop();

    return postfix;
}

// ✅ Convert Infix → Prefix
string infixToPrefix(string infix) {
    reverse(infix.begin(), infix.end());

    // Reverse brackets
    for (int i = 0; i < infix.length(); i++) {
        if (infix[i] == '(') infix[i] = ')';
        else if (infix[i] == ')') infix[i] = '(';
    }

    string postfix = infixToPostfix(infix);
    reverse(postfix.begin(), postfix.end());
    return postfix;
}

// ===================== MAIN PROGRAM =====================
int main() {
    string infix;

    cout << "\nEnter Infix Expression: ";
    cin >> infix;

    string postfix = infixToPostfix(infix);
    cout << "Postfix: " << postfix << endl;

    string prefix = infixToPrefix(infix);
    cout << "Prefix: " << prefix << endl;

    return 0;
}
