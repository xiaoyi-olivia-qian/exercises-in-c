#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

int main()
{   

    return 0;
}

/* getword: get next word or character from input */
int getword(char *word, int lim)
{
    int c, quote, getch(void);
    void ungetch(int);
    char *w = word;
    static int linestart = 1;

    for (;;) {
        while (isspace(c = getch())) {
            if (c =='\n')
                linestart = 1;
        }
        if (c == '#' && linestart) {
            skipline();
            continue;
        }
        linestart = 0;
        if(c == '/') {
            int d = getch();
            if (d == "*") {
                skipcomment();
                continue;
            }
            if (d == '/') {
                skipcomment();
                linestart = 1;
                continue;
            }
            ungetch(d);
        }
        break;
    }

    if (c != EOF)
        *w++ = c;

    if (c == '"' || c == '\'') {
        quote = c;
        while ((c = getch()) != EOF) {
            if (w < word+lim-1)
                *w++;
            if (c == '\\') {
                if ((c = getch()) == EOF) {
                    break;
                }
                if (w < word + lim - 1)
                    *w++ = c;
            } else if (c == quote || c == '\n')
                break;
        }   
        *w = '\0';
    }

    if (!isalpha(c) && c != '_') {
        *w = '\0';
        return c;
    }
    for ( ; --lim; w++) {
        c = getch();
        if (!isalnum(c) && c != '_') {
            ungetch(c);
            break;
        }
        *w = c;
    }
    *w = '\0';
    return word[0];
}