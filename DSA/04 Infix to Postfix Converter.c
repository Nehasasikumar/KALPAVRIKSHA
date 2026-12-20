#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 101

int precedence(char ch) {
    if(ch == '^') return 3;
    if(ch == '*' || ch == '/') return 2;
    if(ch == '+' || ch == '-') return 1;
    return 0;
}

int isOperator(char ch) {
    return ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '^';
}

int isValid(char str[]) {
    int len = strlen(str);
    if(len < 1 || len > 100) return 0;
    int expectOperand = 1;
    int brackets = 0;
    for(int i = 0; i < len; i++) {
        char ch = str[i];
        if(islower(ch) || isdigit(ch)) {
            if(!expectOperand) return 0;
            expectOperand = 0;
        }
        else if(ch == '(') {
            if(!expectOperand) return 0;
            brackets++;
        }
        else if(ch == ')') {
            if(expectOperand || brackets == 0) return 0;
            brackets--;
            expectOperand = 0;
        }
        else if(isOperator(ch)) {
            if(expectOperand) return 0;
            expectOperand = 1;
        }
        else {
            return 0;
        }
    }
    if(expectOperand || brackets != 0) return 0;
    return 1;
}

void infixToPostfix(char str[]) {
    char stack[MAX];
    char postfix[MAX];
    int top = -1;
    int k = 0;
    for(int i = 0; str[i] != '\0'; i++) {
        char ch = str[i];

        if(islower(ch) || isdigit(ch)) {
            postfix[k++] = ch;
        }
        else if(ch == '(') {
            stack[++top] = ch;
        }
        else if(ch == ')') {
            while(top != -1 && stack[top] != '(') {
                postfix[k++] = stack[top--];
            }
            top--;
        }
        else if(isOperator(ch)) {
            while(top != -1 && stack[top] != '(' &&
                 (precedence(stack[top]) > precedence(ch) ||
                 (precedence(stack[top]) == precedence(ch) && ch != '^'))) {
                postfix[k++] = stack[top--];
            }
            stack[++top] = ch;
        }
    }
    while(top != -1) {
        postfix[k++] = stack[top--];
    }
    postfix[k] = '\0';
    printf("%s\n", postfix);
}

int main() {
    char str[MAX];
    if(fgets(str, sizeof(str), stdin) == NULL) {
        printf("Error: Invalid input.\n");
        return 0;
    }
    str[strcspn(str, "\n")] = '\0';
    if(!isValid(str)) {
        printf("Error: Invalid input.\n");
        return 0;
    }
    infixToPostfix(str);
    return 0;
}