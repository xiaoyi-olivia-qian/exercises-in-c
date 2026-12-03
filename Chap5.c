#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

int getint(int *);
int getfloat(float *);

int main()
{
    return 0;
}

/* getint: get next integer from input into *pn */
int getint(int *pn)
{
    int c, sign, signc;
    while (isspace(c = getch())) /* skip white space */
        ;
    if (!isdigit(c) && c != EOF && c != '+' && c != '-') {
        ungetch(c); /* it is not a number */
        return 0;
    }
    sign = (c == '-') ? -1 : 1;
    signc = c;
    if (c == '+' || c == '-')
        c = getch();
        if (!isdigit(c)) {
            if (c != EOF)
                ungetch(c);
            ungetch(signc);
            return 0;
        }
    for (*pn = 0; isdigit(c); c = getch())
        *pn = 10 * *pn + (c - '0');
    *pn *= sign;
    if (c != EOF)
        ungetch(c);
    return c;
} 

// 5.3
/* mystrcat: concatenate t to end of s; s must be big enough */
void mystrcat(char *s, char *t)
{
    while (*s != '\0')
        s++;
    // while (*t != '\0') {
    //     *s = *t;
    //     s++;
    //     t++;
    // } 

    // *s = '\0';

    while ((*s++ = *t++) != '\0')
        ;
}