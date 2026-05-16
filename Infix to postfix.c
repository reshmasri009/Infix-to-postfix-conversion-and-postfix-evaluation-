#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX 100

// Operator stack
char stack[MAX];
int top = -1;

// Evaluation stack
int evalStack[MAX];
int evalTop = -1;

// Precedence function
int precedence(char op) {
    if(op == '+' || op == '-') return 1;
    if(op == '*' || op == '/') return 2;
    if(op == '^') return 3;
    return 0;
}

// Stack operations for operators
void push(char c) {
    stack[++top] = c;
}
char pop() {
    return stack[top--];
}
char peek() {
    return stack[top];
}

// Stack operations for evaluation
void evalPush(int val) {
    evalStack[++evalTop] = val;
}
int evalPop() {
    return evalStack[evalTop--];
}

// Convert infix to postfix
void infixToPostfix(char infix[], char postfix[]) {
    int i, k = 0;
    for(i = 0; infix[i] != '\0'; i++) {
        char c = infix[i];
        
        if(isalnum(c)) { // operand
            postfix[k++] = c;
        }
        else if(c == '(') {
            push(c);
        }
        else if(c == ')') {
            while(top != -1 && peek() != '(') {
                postfix[k++] = pop();
            }
            pop(); // remove '('
        }
        else { // operator
            while(top != -1 && precedence(peek()) >= precedence(c)) {
                postfix[k++] = pop();
            }
            push(c);
        }
    }
    while(top != -1) {
        postfix[k++] = pop();
    }
    postfix[k] = '\0';
}

// Evaluate postfix
int evaluatePostfix(char postfix[]) {
    int i;
    for(i = 0; postfix[i] != '\0'; i++) {
        char c = postfix[i];
        if(isdigit(c)) {
            evalPush(c - '0'); // convert char to int
        }
        else {
            int val2 = evalPop();
            int val1 = evalPop();
            switch(c) {
                case '+': evalPush(val1 + val2); break;
                case '-': evalPush(val1 - val2); break;
                case '*': evalPush(val1 * val2); break;
                case '/': evalPush(val1 / val2); break;
            }
        }
    }
    return evalPop();
}

int main() {
    char infix[MAX], postfix[MAX];
    printf("Enter infix expression (operands as single digits): ");
    scanf("%s", infix);

    infixToPostfix(infix, postfix);
    printf("Postfix Expression: %s\n", postfix);

    int result = evaluatePostfix(postfix);
    printf("Evaluation Result: %d\n", result);

    return 0;
}

