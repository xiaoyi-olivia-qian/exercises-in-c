#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main(int argc, char *argv[])
{   
    char line[100];

    while (fgets(line, sizeof line, stdin) != NULL)
        printf("got: %s", line);
        
    return 0;
}