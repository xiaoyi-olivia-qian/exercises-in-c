#include <stdio.h>
#include <limits.h>
#include <ctype.h>

void print_ranges();
int htoi(const char s[]);
unsigned setbits(unsigned x, int p, int n, unsigned y);
unsigned invert(unsigned x, int p, int n);
unsigned rightrot(unsigned x, int n);

int main(int argc, char *argv[])
{
    // print_ranges();
    // printf("%d\n", htoi("0x1A3"));
    // printf("%u\n", setbits(0b010110u,  4, 3, 0b110011u));
    // printf("%u\n", invert(0b110110u, 4, 3));
    for (int i = 0; i < argc; i++)
        printf("argv[%d] = %s\n", i, argv[i]);
    printf("%u\n", rightrot(0b1010110u, 3));
    
    return 0;
}

// E2.1
void print_ranges()
{   
    printf("char: %d to %d\n", SCHAR_MIN, SCHAR_MAX);
    printf("char: 0 to %u\n", UCHAR_MAX);
    putchar('\n');
    printf("short: %d to %d\n", SHRT_MIN, SHRT_MAX);
    printf("short: %d to %u\n", 0, USHRT_MAX);
    putchar('\n');
    printf("int: %d to %d\n", INT_MIN, INT_MAX);
    printf("int: %d to %u\n", 0, UINT_MAX);
    putchar('\n');
    printf("long: %d to %ld\n", LONG_MIN, LONG_MAX);
    printf("long: %d to %lu\n", 0, ULONG_MAX);
    putchar('\n');
    printf("llong: %d to %lld\n", LLONG_MIN, LLONG_MAX);
    printf("llong: %d to %llu\n", 0, ULLONG_MAX);
}

// E 2.3
int htoi(const char s[])
{
    int i = 0;
    int n = 0;
    int d;

    if (s[i] == '0' && (s[i+1] == 'x' || s[i+1] == 'X')) {
        i += 2;
    }

    for ( ; s[i] != '\0'; i++) {
        if ('0' <= s[i] && s[i] <= '9') {
            d = s[i] - '0';
        } else if ('a' <= s[i] && s[i] <= 'f') {
            d = s[i] - 'a' + 10;
        } else if ('A' <= s[i] && s[i] <= 'F') {
            d = s[i] - 'A' + 10;
        } else {
            break;
        }
        n = 16 * n + d;
    }
    return n;
}

// E 2.4
void squeeze(char s1[], char s2[])
{
    int i, j, k;
    int c;

    for (k = 0; s2[k] != '\0'; k++) {
        c = s2[k];
        for (i = j = 0; s1[i] != '\0'; i++) {
            if (s1[i] != c) {
                s1[j++] = s1[i];
            }
        }
        s1[j] = '\0';
    }

    for (int i = 0; s1[i] != '\0'; i++) {
        putchar(s1[i]);
    }
}

// E 2.5
int any(char s1[], char s2[])
{
    unsigned char in_s2[256] = {0};

    for (int i = 0; s2[i] != '\0'; i++) {
        in_s2[(unsigned char)s2[i]] = 1;
    }

    for (int i = 0; s1[i] != '\0'; i++) {
        if (in_s2[(unsigned char)s1[i]]) {
            return i;
        }
    }
    return -1;
}

// E 2.6
unsigned setbits(unsigned x, int p, int n, unsigned y)
{
    int shift = p+1-n;

    unsigned field = ~(~0U << n);

    unsigned x_cleared = x & ~(field << shift);
    unsigned y_bit = (y & field) << shift;

    return x_cleared | y_bit;
}

// E 2.7
unsigned invert(unsigned x, int p, int n)
{
    int shift = p+1-n;
    unsigned field = (~(~0u << n)); // 011100
    unsigned bit_mask = field << shift;
    printf("%u\n", bit_mask);

    return x ^ field;
}

// E2.8
unsigned rightrot(unsigned x, int n)
{
    unsigned w = sizeof(unsigned) * CHAR_BIT; ;
    n = n % w; // means how many bits to rotate after removing full 32-bits

    return (x >> n) | (x << (w-n));
}

// E2.9
int lower(int c)
{
    return (c >= 'A' && c <= 'Z') ? (c = 'a' - 'A') : c;

}