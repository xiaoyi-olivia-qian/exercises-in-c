#include <stdio.h>
#include <limits.h>
#include <ctype.h>
#include <string.h>

int strindex(char s[], char t[]);
double atof(const char s[]);
void itoa(int n, char s[]);
int digits(int n, char s[], int i);
void reverse(char s[], int i, int j);


int main()
{
    char s[12];
    // printf("%d\n", strindex("hellow worldx", "ldx"));
    // printf("%f\n", atof("123.45e-1"));
    
    // itoa(123, s);  
    // printf("%s\n", s);

    char a[] = "abcd";
    reverse(a, 0, strlen(a)-1);
    printf("%s", a);

    return 0;
}

// E4.1
int strindex(char s[], char t[])
{
    int i, j, k;
    int rightmost = -1;
    
    if(t[0] == '\0') {
        return 0;
    }

    for(i = 0; s[i] != '\0'; i++) {
        j= i;
        k = 0;
        while (t[k] != '\0' && s[j] == t[k]) {
            j++;
            k++;
        }
        if (t[k] == '\0') {
            rightmost = i;
        }
    }

    return rightmost;
}

// 4.2
double atof(const char s[])
{
    double val, power;
    int i, sign, exp_sign, exp;

    for (i = 0; isspace(s[i]); i++);

    sign = (s[i] == '-') ? -1 : 1;
    if (s[i] == '+' || s[i] == '-')
        i++;
    
    for (val = 0.0; isdigit(s[i]); i++)
        val = 10.0 * val + (s[i] - '0');

    if (s[i] == '.')
        i++;
    for (power = 1.0; isdigit(s[i]); i++) {
        val = 10.0 * val + (s[i] - '0');
        power *= 10.0;
    }
    val = sign * val / power;

    if (s[i] == 'e' || s[i] == 'E') {
        i++;

        exp_sign = (s[i] == '-') ? -1 : 1;
        if(s[i] == '+' || s[i] == '-')
            i++;

        for (exp = 0; isdigit(s[i]); i++) {
            exp = 10 * exp + (s[i] - '0');
        }

        if (exp_sign < 0) {
            while (exp > 0) {
                val /= 10.0;
                exp--;
            }
        } else {
            while (exp > 0) {
                val *= 10.0;
                exp--;
            }
        }
    }
    return val;
}

// 4.12

int digits(int n, char s[], int i)
{
    if (n / 10)
        i = digits(n/10, s, i);
    s[i++] = n%10 + '0';
    return i;
}
void itoa(int n, char s[])
{    
    int i = 0;
    i = digits(n, s, i);

    s[i] = '\0';
}

// 4.13
void reverse(char s[], int i, int j)
{
    char tmp;
    if (i < j) {
        tmp = s[i];
        s[i] = s[j];
        s[j] = tmp;
        reverse(s, i+1, j-1);
    }
}