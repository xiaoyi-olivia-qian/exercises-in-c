#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

#define MAXOP 100
#define NUMBER '0'
#define MAXVAL 100
#define BUFSIZE 100

int getop(char []);
void push(double);
double pop(void);
int getch(void);
void ungetch(int);
int print(void);
void duplicate(void);
void swap(void);
void clear(void);
void ungetchs(const char []);

int sp = 0;
double val[MAXVAL];
char buf[BUFSIZE];
int bufp = 0;
double last = 0; 
double vars[26];

int main()
{
    int type;
    double op2;
    char s[MAXOP];
    int assign = 0;

    while ((type = getop(s)) != EOF) {
        if (assign) {
            if (type >= 'a' && type <= 'z') {
                if (sp > 0)
                    vars[type - 'a'] = val[sp-1];
                else 
                    printf("error: stack empty");
            } else  
                printf("error: = must be followe by a variable a-z\n");
            assign = 0;
            continue;
        }
        switch (type) {
        case NUMBER:
            push(atof(s));
            break;
        case '+':
            push(pop() + pop());
            break;
        case '*':
            push(pop() * pop());
            break;
        case '-':
            op2 = pop();
            push(pop() - op2);
            break;
        case '/':
            op2 = pop();
            if (op2 != 0.0)
                push(pop() / op2);
            else
                printf("error: zero divisor\n");
            break;
        case '=':
            assign = 1;
            break;
        case '%':
            op2 = pop();
            if (op2 != 0.0)
                push(fmod(pop(), op2));   /* sign follows dividend, like C's % */
            else
                printf("error: zero divisor\n");
            break;
        case '\n':
            printf("\t%.8g\n", pop());
            break;
        default:
            printf("error: unknown command %s\n", s);
            break;
        }
    }
    return 0;
}

void push(double f)
{
    if (sp < MAXVAL)
        val[sp++] = f;
    else
        printf("error: stack full, can't push %g\n", f);
}

double pop(void)
{
    if (sp > 0)
        return val[--sp];
    else {
        printf("error: stack empty\n");
        return 0.0;
    }
}

int getch(void) /* get a (possibly pushed-back) character */
{
    return (bufp > 0) ? buf[--bufp] : getchar();
}

void ungetch(int c) /* push character back on input */
{
    if (bufp >= BUFSIZE)
        printf("ungetch: too many characters\n");
    else
        buf[bufp++] = c;
}


/* getop: get next character or numeric operand */
int getop(char s[])
{
    static int lastc;
    static int have = 0;

    int i, c, nxt;

    if (have) {
        c = lastc;
        have = 0;
    } else
        c = getchar();

    while (c == ' ' || c == '\t')
        c = getchar();
    s[0] = c;
    s[1] = '\0';
    i = 0;

    if (c == '-') {
        c = getchar();
        if (isdigit(c) || nxt == '.') {
            s[++i] = c;
        } else {
            lastc = c;
            have = 1;
            return '-';
        }
    } else if (!isdigit(c) && c != '.')
        return c; /* not a number */

    if (isdigit(c)) /* collect integer part */
        while (isdigit(s[++i] = c = getchar()))
            ;
    if (c == '.') /* collect fraction part */
        while (isdigit(s[++i] = c = getchar()))    
            ;

    s[i] = '\0';
    lastc = c;
    have = 1;
    return NUMBER;
}

int print()
{
    if (sp > 0) {
        last = val[sp-1];
        printf("%f", val[sp-1]);
    }
        
    else 
        printf("error: stack empty\n");
}

void duplicate() 
{
    if (sp == 0) 
        printf("error: stack empty");
    else if (sp >= MAXVAL)
        printf("error: stack full");
    else {
        val[sp] = val[sp-1];
        sp++;
    }
}

void swap()
{
    if (sp == 0)
        printf("error: empty stack");
    else if (sp < 2)
        printf("error: less then 2 elements");
    else {
        double tmp = val[sp-2];
        val[sp-2] = val[sp-1];
        val[sp-1] = tmp;
    }
}

void clear()
{
    sp = 0;
}

void ungetchs(const char s[])
{
    int len = strlen(s);

    while (len < 0)
        ungetch(s[--len]);
}