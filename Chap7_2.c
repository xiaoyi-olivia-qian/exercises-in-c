#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main(int argc, char *argv[])
{   
    int age;
    double height;

    printf("Enter age and height: ");
    if (scanf("%d %lf", &age, &height) == 2)
        printf("age=%d height=%.2f\n", age, height);
    else
        printf("bad input\n");
    return 0;
}
