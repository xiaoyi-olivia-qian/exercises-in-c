#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main(int argc, char *argv[])
{
    char const *name = argv[0];
    int to_lower = 0;
    int c;
    if ((strstr(name, "lower") != NULL))
        to_lower = 1;

    while ((c = getchar()) != EOF) {
        if (to_lower)
            putchar(tolower(c));
        else 
            putchar(toupper(c));
    }
    return 0;
}
