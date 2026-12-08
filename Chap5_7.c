#include <stdio.h>
#include <string.h>

// 5.7
// Same sorting program as section 5.6, but readlines stores the text of the
// lines in a char array supplied by main instead of calling alloc.

#define MAXLINES 5000           /* max #lines to be sorted */
#define MAXLEN   1000           /* max length of any input line */
#define MAXSTOR  (MAXLINES * 50) /* total space for the text of all lines */

char *lineptr[MAXLINES];        /* pointers to text lines */

int readlines(char *lineptr[], int maxlines, char *linestor, int maxstor);
void writelines(char *lineptr[], int nlines);
void qsort_lines(char *v[], int left, int right);
int my_getline(char *s, int lim);

/* sort input lines */
int main()
{
    char linestor[MAXSTOR];     /* the storage readlines fills: lives in main now */
    int nlines;                 /* number of input lines read */

    if ((nlines = readlines(lineptr, MAXLINES, linestor, MAXSTOR)) >= 0) {
        qsort_lines(lineptr, 0, nlines - 1);
        writelines(lineptr, nlines);
        return 0;
    } else {
        printf("error: input too big to sort\n");
        return 1;
    }
}

/* readlines: read input lines into linestor, one after another;
   lineptr[i] points at the start of line i inside linestor.
   Returns the number of lines, or -1 if lines or storage run out. */
int readlines(char *lineptr[], int maxlines, char *linestor, int maxstor)
{
    int len, nlines;
    char line[MAXLEN];
    char *p = linestor;                 /* next free spot in linestor */
    char *linestop = linestor + maxstor; /* one past the end of linestor */

    nlines = 0;
    while ((len = my_getline(line, MAXLEN)) > 0) {
        if (line[len - 1] == '\n')
            line[--len] = '\0'; /* delete newline */
        if (nlines >= maxlines || p + len + 1 > linestop)
            return -1;          /* need len chars + 1 for the '\0' */
        strcpy(p, line);
        lineptr[nlines++] = p;
        p += len + 1;           /* skip past this line and its '\0' */
    }
    return nlines;
}

/* writelines: write output lines */
void writelines(char *lineptr[], int nlines)
{
    while (nlines-- > 0)
        printf("%s\n", *lineptr++);
}

/* qsort_lines: sort v[left]...v[right] into increasing order
   (named qsort_lines so it doesn't clash with qsort in <stdlib.h>) */
void qsort_lines(char *v[], int left, int right)
{
    int i, last;
    void swap(char *v[], int i, int j);

    if (left >= right)          /* do nothing if array contains */
        return;                 /* fewer than two elements */
    swap(v, left, (left + right) / 2);
    last = left;
    for (i = left + 1; i <= right; i++)
        if (strcmp(v[i], v[left]) < 0)
            swap(v, ++last, i);
    swap(v, left, last);
    qsort_lines(v, left, last - 1);
    qsort_lines(v, last + 1, right);
}

/* swap: interchange v[i] and v[j] */
void swap(char *v[], int i, int j)
{
    char *temp;

    temp = v[i];
    v[i] = v[j];
    v[j] = temp;
}

/* my_getline: read a line into s, return length (includes the '\n') */
int my_getline(char *s, int lim)
{
    int c = 0, i;

    for (i = 0; i < lim - 1 && (c = getchar()) != EOF && c != '\n'; ++i)
        s[i] = c;
    if (c == '\n') {
        s[i] = c;
        ++i;
    }
    s[i] = '\0';
    return i;
}
