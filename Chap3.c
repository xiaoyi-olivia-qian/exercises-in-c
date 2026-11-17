#include <stdio.h>
#include <limits.h>
#include <ctype.h>


int main()
{
    
    return 0;
}

int bSearch1(int x, int v[], int n)
{
    int low = 0, high = n - 1, mid;
    while (low < high) {
        mid = low + (high-low)/2;
        if (x <= v[mid]) {
            high = mid;
        } else {
            low = mid + 1;
        }
    }
    return (n > 0 && v[low] == x) ? low : -1;
}
