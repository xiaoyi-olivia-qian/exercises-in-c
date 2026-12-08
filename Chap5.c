#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

int getint(int *);
int getfloat(float *);
int strend(char *s,char *t);
char *my_strcpy(char *s, const char *t, int n);
char *my_strcat(char *s, char *t, int n);
int my_strncmp(const char *s, const char *t, int n);

int main()
{   
    // char s[] = "aeiou";
    // my_strcpy(s, "abcdefg", 3);
    // printf("%s\n", s); 

    // my_strcat(s, "efghijk", 3);
    // printf("%s\n", s); 

    printf("%d\n", my_strncmp("abcde", "aeioiu", 3)); 

    return 0;
}

/* getint: get next integer from input into *pn */
// int getint(int *pn)
// {
//     int c, sign, signc;
//     while (isspace(c = getc())) /* skip white space */
//         ;
//     if (!isdigit(c) && c != EOF && c != '+' && c != '-') {
//         ungetch(c); /* it is not a number */
//         return 0;
//     }
//     sign = (c == '-') ? -1 : 1;
//     signc = c;
//     if (c == '+' || c == '-')
//         c = getc();
//         if (!isdigit(c)) {
//             if (c != EOF)
//                 ungetch(c);
//             ungetch(signc);
//             return 0;
//         }
//     for (*pn = 0; isdigit(c); c = getch())
//         *pn = 10 * *pn + (c - '0');
//     *pn *= sign;
//     if (c != EOF)
//         ungetch(c);
//     return c;
// } 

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

// 5.4
int strend(char *s,char *t)
{
    char *ogs = s;
    char *ogt = t;

    while (*s != '\0')
        s++;
    while (*t != '\0')
        t++;
    
    while (t > ogt && s > ogs) {
        t--;
        s--;
        if (*t != *s)
            return 0;
    }
    return t == ogt;
}

// 5.5
/* copy at most n chars of t to s; pad with '\0' if t is shorter than n.
   Note: s is NOT null-terminated if strlen(t) >= n (same as the library). */
char *my_strcpy(char *s, const char *t, int n)
{
    char *start = s;
    while (n > 0) {
        if (*t == '\0') {
            *s = '\0';
        } else {
            *s = *t;
            t++;
        }
        s++;
        n--;
    }
    return start;
}

/* append at most n chars of t to the end of s; always terminate s */
char *my_strcat(char *s, char *t, int n)
{
    char *start = s;
    while (*s != '\0')
        s++;
    
    while (n > 0 && *t != '\0') {
        *s = *t;
        s++;
        t++;
        n--;
    }
    *s = '\0';
    return start;
}

/* compare at most n chars of s and t: <0 if s<t, 0 if equal, >0 if s>t */
int my_strncmp(const char *s, const char *t, int n)
{
    for ( ; n > 0; s++, t++, n--) {
        if (*s != *t)
            return *s - *t;
        if (*s == '\0') 
            return 0;
    }
    return 0;
}