#include <stdio.h>
#include <ctype.h>
#include <math.h>
#define MAX 100

double numStack[MAX];
int numTop = -1;

char opStack[MAX];
int opTop = -1;
void pushNum(double num) {
    numStack[++numTop] = num;
}

double popNum() {
    return numStack[numTop--];
}
void pushOp(char op) {
    opStack[++opTop] = op;
}
char popOp() {
    return opStack[opTop--];
}

int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    if (op == '^') return 3;
    return 0;
}

double applyOp(double a, double b, char op) {
    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': return a / b;
        case '^': return pow(a, b);
    }
    return 0;
}

double evaluate(char *exp) {
    int i = 0;

    while (exp[i] != '\0') {

        if (exp[i] == ' ') {
            i++;
            continue;
        }

        if (isdigit(exp[i])) {
            double val = 0;

            while (isdigit(exp[i])) {
                val = (val * 10) + (exp[i] - '0');
                i++;
            }

            pushNum(val);
            continue;
        }
        if (exp[i] == '(') {
            pushOp(exp[i]);
            i++;
            continue;
        }

        if (exp[i] == ')') {
            while (opStack[opTop] != '(') {
                double b = popNum();
                double a = popNum();
                char op = popOp();
                pushNum(applyOp(a, b, op));
            }
            popOp();
            i++;
            continue;
        }
        while (opTop != -1 &&
               precedence(opStack[opTop]) >= precedence(exp[i])) {
            double b = popNum();
            double a = popNum();
            char op = popOp();
            pushNum(applyOp(a, b, op));
        }

        pushOp(exp[i]);
        i++;
    }

    while (opTop != -1) {
        double b = popNum();
        double a = popNum();
        char op = popOp();
        pushNum(applyOp(a, b, op));
    }

    return popNum();
}

int main() {
    char exp[MAX];

    printf("Enter arithmetic expression: ");
    scanf("%[^\n]s", exp);

    printf("Result = %.2f\n", evaluate(exp));

    return 0;
}
