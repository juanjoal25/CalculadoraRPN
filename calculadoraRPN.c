#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>

#define MAXTOK 1024
#define STACK_MAX 1000
#define LINE_MAX 4096

typedef struct
{
    double items[STACK_MAX];
    int top;
} Stack;

void init(Stack *s) { s->top = 0; }
int empty(Stack *s) { return s->top == 0; }
int full(Stack *s) { return s->top >= STACK_MAX; }

int push(Stack *s, double v)
{
    if (full(s))
        return 0;
    s->items[s->top++] = v;
    return 1;
}
int pop(Stack *s, double *out)
{
    if (empty(s))
        return 0;
    *out = s->items[--s->top];
    return 1;
}
void clear_stack(Stack *s) { s->top = 0; }

void print_top(Stack *s)
{
    if (empty(s))
    {
        printf("Pila vacía.\n");
    }
    else
    {
        printf("%g\n", s->items[s->top - 1]);
    }
}

int is_name_token(const char *t)
{
    // token starting with letter -> function or command
    return isalpha((unsigned char)t[0]);
}

void handle_token(Stack *s, const char *tok)
{
    char *end;
    double a, b, res;

    // Try parse number (supports decimals, negative, scientific)
    end = NULL;
    double val = strtod(tok, &end);
    if (end != tok && *end == '\0')
    {
        if (!push(s, val))
            printf("Error: pila llena.\n");
        return;
    }

    // If token is alphabetical, handle functions/commands
    if (is_name_token(tok))
    {
        if (strcmp(tok, "sin") == 0)
        {
            if (!pop(s, &a))
            {
                printf("Error: operandos insuficientes para sin\n");
                return;
            }
            push(s, sin(a));
            return;
        }
        if (strcmp(tok, "cos") == 0)
        {
            if (!pop(s, &a))
            {
                printf("Error: operandos insuficientes para cos\n");
                return;
            }
            push(s, cos(a));
            return;
        }
        if (strcmp(tok, "tan") == 0)
        {
            if (!pop(s, &a))
            {
                printf("Error: operandos insuficientes para tan\n");
                return;
            }
            push(s, tan(a));
            return;
        }
        if (strcmp(tok, "sqrt") == 0)
        {
            if (!pop(s, &a))
            {
                printf("Error: operandos insuficientes para sqrt\n");
                return;
            }
            if (a < 0)
            {
                printf("Error: sqrt de negativo\n");
                return;
            }
            push(s, sqrt(a));
            return;
        }
        if (strcmp(tok, "log") == 0)
        {
            if (!pop(s, &a))
            {
                printf("Error: operandos insuficientes para log\n");
                return;
            }
            if (a <= 0)
            {
                printf("Error: log de <= 0\n");
                return;
            }
            push(s, log(a));
            return;
        }
        // commands single-letter: p, c, q
        if (strcmp(tok, "p") == 0)
        {
            print_top(s);
            return;
        }
        if (strcmp(tok, "c") == 0)
        {
            clear_stack(s);
            printf("Pila limpiada.\n");
            return;
        }
        if (strcmp(tok, "q") == 0)
        {
            printf("Saliendo...\n");
            exit(0);
        }

        printf("Token desconocido: %s\n", tok);
        return;
    }

    // Otherwise token might be operator characters
    if (strlen(tok) == 1)
    {
        char op = tok[0];
        switch (op)
        {
        case '+':
            if (!pop(s, &b) || !pop(s, &a))
            {
                printf("Error: operandos insuficientes para +\n");
                return;
            }
            push(s, a + b);
            return;
        case '-':
            if (!pop(s, &b) || !pop(s, &a))
            {
                printf("Error: operandos insuficientes para -\n");
                return;
            }
            push(s, a - b);
            return;
        case '*':
            if (!pop(s, &b) || !pop(s, &a))
            {
                printf("Error: operandos insuficientes para *\n");
                return;
            }
            push(s, a * b);
            return;
        case '/':
            if (!pop(s, &b) || !pop(s, &a))
            {
                printf("Error: operandos insuficientes para /\n");
                return;
            }
            if (b == 0)
            {
                printf("Error: división por cero\n");
                return;
            }
            push(s, a / b);
            return;
        case '^':
            if (!pop(s, &b) || !pop(s, &a))
            {
                printf("Error: operandos insuficientes para ^\n");
                return;
            }
            push(s, pow(a, b));
            return;
        default:
            printf("Operador desconocido: %c\n", op);
            return;
        }
    }

    // fallback
    printf("Token inválido: %s\n", tok);
}

int main(void)
{
    char line[LINE_MAX];
    Stack s;
    init(&s);

    printf("Calculadora RPN en C. Escribe expresiones en RPN separadas por espacios.\n");
    printf("Operadores: + - * / ^  Funciones: sin cos tan sqrt log\n");
    printf("Comandos: p (print top), c (clear), q (quit)\n");
    printf("Ejemplo: 3 4 + 2 *  => 14\n\n");

    while (1)
    {
        if (!fgets(line, sizeof line, stdin))
            break;
        // remove newline
        line[strcspn(line, "\r\n")] = 0;
        if (strlen(line) == 0)
            continue;

        // tokenize
        char *tok = strtok(line, " \t");
        while (tok)
        {
            handle_token(&s, tok);
            tok = strtok(NULL, " \t");
        }

        // after processing the line, if stack has elements show top
        if (!empty(&s))
        {
            printf("Top: %g\n", s.items[s.top - 1]);
        }
        else
        {
            printf("Pila vacía.\n");
        }
    }

    return 0;
}