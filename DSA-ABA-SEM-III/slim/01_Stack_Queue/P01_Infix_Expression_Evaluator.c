/* P01: Infix expression evaluator using two stacks (infix -> postfix -> value) */
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#define MAX 256

static char opStack[MAX];  static int opTop = -1;
static long valStack[MAX]; static int valTop = -1;
static char postfix[MAX][24]; static int pCount = 0;

static int prec(char c) {
    switch (c) {
        case '+': case '-': return 1;
        case '*': case '/': case '%': return 2;
        case '^': return 3;
    }
    return 0;
}
static void fail(const char *msg) { printf("Error: %s\n", msg); exit(1); }
static void emitTok(const char *t) { strcpy(postfix[pCount++], t); }
static void emitOp(char c) { postfix[pCount][0] = c; postfix[pCount][1] = '\0'; pCount++; }
static long ipow(long b, long e) { long r = 1; while (e-- > 0) r *= b; return r; }

int main(void) {
    char s[MAX];
    if (!fgets(s, sizeof s, stdin)) fail("no input");
    int i = 0, n = (int)strlen(s);

    /* Phase 1: infix -> postfix (shunting-yard) */
    while (i < n) {
        if (isspace((unsigned char)s[i])) { i++; continue; }
        if (isdigit((unsigned char)s[i])) {
            char buf[24]; int j = 0;
            while (isdigit((unsigned char)s[i])) { if (j >= 18) fail("number too large"); buf[j++] = s[i++]; }
            buf[j] = '\0'; emitTok(buf);
        } else if (s[i] == '(') { opStack[++opTop] = '('; i++; }
        else if (s[i] == ')') {
            while (opTop >= 0 && opStack[opTop] != '(') emitOp(opStack[opTop--]);
            if (opTop < 0) fail("mismatched parentheses");
            opTop--; i++;
        } else if (strchr("+-*/%^", s[i])) {
            char c = s[i];
            while (opTop >= 0 && opStack[opTop] != '(' &&
                   (prec(opStack[opTop]) > prec(c) || (prec(opStack[opTop]) == prec(c) && c != '^')))
                emitOp(opStack[opTop--]);
            opStack[++opTop] = c; i++;
        } else fail("invalid character in expression");
    }
    while (opTop >= 0) {
        if (opStack[opTop] == '(') fail("mismatched parentheses");
        emitOp(opStack[opTop--]);
    }

    printf("Postfix : ");
    for (int k = 0; k < pCount; k++) printf("%s ", postfix[k]);
    printf("\n");

    /* Phase 2: evaluate postfix */
    for (int k = 0; k < pCount; k++) {
        if (isdigit((unsigned char)postfix[k][0])) { valStack[++valTop] = atol(postfix[k]); continue; }
        if (valTop < 1) fail("malformed expression");
        long b = valStack[valTop--], a = valStack[valTop--], r = 0;
        switch (postfix[k][0]) {
            case '+': r = a + b; break;
            case '-': r = a - b; break;
            case '*': r = a * b; break;
            case '/': if (b == 0) fail("division by zero"); r = a / b; break;
            case '%': if (b == 0) fail("modulo by zero");   r = a % b; break;
            case '^': r = ipow(a, b); break;
        }
        valStack[++valTop] = r;
    }
    if (valTop != 0) fail("malformed expression");
    printf("Result  : %ld\n", valStack[0]);
    return 0;
}
