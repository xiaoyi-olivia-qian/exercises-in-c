#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

#define MAXWORD 100
#define MAXNAMES 5000
#define NKEYS (sizeof keywords / sizeof keywords[0])

struct tnode {
    char *word;
    struct tnode *left;
    struct tnode *right;
};

struct tnode *addtree(struct tnode*, char *);
void collect(struct tnode *);
int iskeyword(char *);

char *names[MAXNAMES];
int numNames = 0;
/*C keywords*/
char *keywords[] = {
    "auto", "break", "case", "char", "const", "continue", "default",
    "do", "double", "else", "enum", "extern", "float", "for", "goto",
    "if", "int", "long", "register", "return", "short", "signed",
    "sizeof", "static", "struct", "switch", "typedef", "union",
    "unsigned", "void", "volatile", "while"
};
    

// int main()
// {   

//     return 0;
// }
int main(int argc, char *argv[])
{
    struct tnode *root = NULL;
    char word[MAXWORD];
    int n = 6, i, j, k;

    if (argc > 1 && argv[1][0] == '-')      /* e.g. vargroup -8 */
        n = atoi(argv[1] + 1);
    if (n <= 0) {
        printf("usage: vargroup [-n] < file.c   (n > 0, default 6)\n");
        return 1;
    }

    while (getword(word, MAXWORD) != EOF)
        if ((isalpha(word[0]) || word[0] == '_') && !iskeyword(word))
            root = addtree(root, word);
    collect(root);

    for (i = 0; i < numNames; i = j) {
        /* find the end of the run of names matching names[i] in n chars */
        for (j = i + 1; j < numNames && strncmp(names[i], names[j], n) == 0; j++)
            ;
        if (j - i > 1) {                    /* 2 or more: it's a group */
            for (k = i; k < j; k++)
                printf("%s\n", names[k]);
            printf("\n");
        }
    }
    return 0;
}

/* addtree: add w at or below p, unless it's already there */
struct tnode *addtree(struct tnode *p, char *w)
{
    int cond;

    if (p == NULL) {
        p = (struct tnode *) malloc(sizeof(struct tnode));
        p->word = (char *) malloc(strlen(w) + 1);
        strcpy(p->word, w);
        p->left = p->right = NULL;
    } else if ((cond = strcmp(w, p->word)) < 0) {
        p->left = addtree(p->left, w);
    } else if (cond > 0)
    {
        p->right = addtree(p->right, w);
    }

    return p;
}

/*collect: copy the words in tree into an array in order*/
void collect(struct tnode *node)
{
    if (node != NULL) {
        collect(node->left);
        if (numNames < MAXNAMES)
            names[numNames++] = node->word;
        collect(node->right);
    }
}

/*iskeyword: is w a C keyword? (binary search) */
int iskeyword(char *w)
{
    int cond;
    int low = 0, high = NKEYS - 1, mid;

    while (low <= high) {
        mid = (low + high)/2;
        if ((cond = strcmp(w, keywords[mid])) < 0) {
            high = mid -1;
        } else if (cond > 0) {
            low = mid + 1;
        } else {
            return 1;
        }
    }
    return 0;
}






// 6.1
/* getword: get next word or character from input */
// int getword(char *word, int lim)
// {
//     int c, quote, getch(void);
//     void ungetch(int);
//     char *w = word;
//     static int linestart = 1;

//     for (;;) {
//         while (isspace(c = getch())) {
//             if (c =='\n')
//                 linestart = 1;
//         }
//         if (c == '#' && linestart) {
//             skipline();
//             continue;
//         }
//         linestart = 0;
//         if(c == '/') {
//             int d = getch();
//             if (d == "*") {
//                 skipcomment();
//                 continue;
//             }
//             if (d == '/') {
//                 skipcomment();
//                 linestart = 1;
//                 continue;
//             }
//             ungetch(d);
//         }
//         break;
//     }

//     if (c != EOF)
//         *w++ = c;

//     if (c == '"' || c == '\'') {
//         quote = c;
//         while ((c = getch()) != EOF) {
//             if (w < word+lim-1)
//                 *w++;
//             if (c == '\\') {
//                 if ((c = getch()) == EOF) {
//                     break;
//                 }
//                 if (w < word + lim - 1)
//                     *w++ = c;
//             } else if (c == quote || c == '\n')
//                 break;
//         }   
//         *w = '\0';
//     }

//     if (!isalpha(c) && c != '_') {
//         *w = '\0';
//         return c;
//     }
//     for ( ; --lim; w++) {
//         c = getch();
//         if (!isalnum(c) && c != '_') {
//             ungetch(c);
//             break;
//         }
//         *w = c;
//     }
//     *w = '\0';
//     return word[0];
// }

// 6.3
struct nlist *undefine(char *key)
{
    struct nlist **pp, *np;

    for (pp = &hashtab[hash(name)]; (np = *pp) != NULL; pp = &np->next) {
        if (strcmp(name, np->name) == 0) {
            *pp = np->next;    /* unlink, works for first or middle */
            free(np->name);
            free(np->defn);
            free(np);
            return 0;
        }
    }
    return -1;
}