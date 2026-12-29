/* 1. A compiler design team needs a tool to convert arithmetic expressions from infix notation to postfix
notation for efficient code generation. The expression contains alphanumeric operands, operators (+, -, *,
/, %, ^), and brackets: (, ), {, }, [, ]. Develop a C program that supports the following::
a. Read an infix expression.
b. Validate the expression for correct bracket nesting and syntax.
c. Convert the valid infix expression to postfix notation.
Note: An input expression is valid if:
• Open brackets must be closed by the same type of brackets.
• Open brackets must be closed in the correct order.
• Every close bracket has a corresponding open brackeT */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

// Stack structure for characters
typedef struct {
    char items[MAX];
    int top;
} Stack;

void initStack(Stack *s) {
    s->top = -1;
}

int isEmpty(Stack *s) {
    return s->top == -1;
}

int isFull(Stack *s) {
    return s->top == MAX - 1;
}

void push(Stack *s, char c) {
    if (!isFull(s)) {
        s->items[++(s->top)] = c;
    }
}

char pop(Stack *s) {
    if (!isEmpty(s)) {
        return s->items[(s->top)--];
    }
    return '\0';
}

char peek(Stack *s) {
    if (!isEmpty(s)) {
        return s->items[s->top];
    }
    return '\0';
}

// Helper functions for operators and brackets
int isOperator(char c) {
    return (c == '+' || c == '-' || c == '*' || c == '/' || c == '%' || c == '^');
}

int isOpenBracket(char c) {
    return (c == '(' || c == '{' || c == '[');
}

int isCloseBracket(char c) {
    return (c == ')' || c == '}' || c == ']');
}

int isMatchingPair(char open, char close) {
    return (open == '(' && close == ')') ||
           (open == '{' && close == '}') ||
           (open == '[' && close == ']');
}

// Operator precedence
int precedence(char op) {
    switch (op) {
        case '^': return 3;
        case '*':
        case '/':
        case '%': return 2;
        case '+':
        case '-': return 1;
        default:  return 0;
    }
}

// Check right-associativity (only '^' is right-associative)
int isRightAssociative(char op) {
    return (op == '^');
}

// Function to validate bracket nesting and basic expression syntax
int validateExpression(const char *expr) {
    Stack s;
    initStack(&s);
    int expectOperand = 1; // 1 if expecting operand/open-bracket, 0 if expecting operator/close-bracket

    for (int i = 0; expr[i] != '\0'; i++) {
        char ch = expr[i];

        if (isspace(ch)) continue;

        if (isalnum(ch)) {
            if (!expectOperand) return 0; // Two operands in a row (e.g., "a b" or ") a")
            expectOperand = 0;
        }
        else if (isOpenBracket(ch)) {
            if (!expectOperand) return 0; // Operand directly followed by '(' (e.g., "a(")
            push(&s, ch);
        }
        else if (isCloseBracket(ch)) {
            if (expectOperand) return 0; // Empty brackets "()" or operator before ')' (e.g., "a+)")
            if (isEmpty(&s) || !isMatchingPair(pop(&s), ch)) {
                return 0; // Mismatched or extra closing bracket
            }
            expectOperand = 0;
        }
        else if (isOperator(ch)) {
            if (expectOperand) return 0; // Leading operator or consecutive operators (e.g., "+a" or "a++b")
            expectOperand = 1;
        }
        else {
            return 0; // Invalid character
        }
    }

    // Valid only if stack is empty (all brackets closed) and expression doesn't end with an operator
    return isEmpty(&s) && !expectOperand;
}

// Function to convert valid infix expression to postfix
void infixToPostfix(const char *infix, char *postfix) {
    Stack s;
    initStack(&s);
    int j = 0;

    for (int i = 0; infix[i] != '\0'; i++) {
        char ch = infix[i];

        if (isspace(ch)) continue;

        // 1. Alphanumeric operand -> add directly to postfix
        if (isalnum(ch)) {
            postfix[j++] = ch;
        }
        // 2. Open bracket -> push to stack
        else if (isOpenBracket(ch)) {
            push(&s, ch);
        }
        // 3. Close bracket -> pop until matching open bracket
        else if (isCloseBracket(ch)) {
            while (!isEmpty(&s) && !isOpenBracket(peek(&s))) {
                postfix[j++] = pop(&s);
            }
            pop(&s); // Discard the matching open bracket
        }
        // 4. Operator -> pop operators with higher/equal precedence
        else if (isOperator(ch)) {
            while (!isEmpty(&s) && isOperator(peek(&s))) {
                char topOp = peek(&s);
                if ((!isRightAssociative(ch) && precedence(ch) <= precedence(topOp)) ||
                    (isRightAssociative(ch) && precedence(ch) < precedence(topOp))) {
                    postfix[j++] = pop(&s);
                } else {
                    break;
                }
            }
            push(&s, ch);
        }
    }

    // Pop remaining operators from the stack
    while (!isEmpty(&s)) {
        postfix[j++] = pop(&s);
    }

    postfix[j] = '\0';
}

int main() {
    char infix[MAX], postfix[MAX];

    printf("Enter an infix expression: ");
    if (fgets(infix, MAX, stdin) != NULL) {
        // Remove trailing newline character if present
        infix[strcspn(infix, "\n")] = '\0';
    }

    if (validateExpression(infix)) {
        infixToPostfix(infix, postfix);
        printf("Valid Expression!\n");
        printf("Postfix Notation: %s\n", postfix);
    } else {
        printf("Invalid Expression! Check bracket nesting or syntax.\n");
    }

    return 0;
}
/*   -----------------OUTPUT----------------
Enter an infix expression: (a+b]*c
Invalid Expression! Check bracket nesting or syntax.

Process returned 0 (0x0)   execution time : 2.931 s
Press any key to continue.

Enter an infix expression: {[a+b]*(c-d)}^e
Valid Expression!
Postfix Notation: ab+cd-*e^

Process returned 0 (0x0)   execution time : 17.744 s
Press any key to continue.   */
