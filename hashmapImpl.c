#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>


/*Implment a HashMap in C
Requirements:
1. Key & Value are Integers
2. Support re-sizing (Array size should be Prime numbers)
3. Support collition(use LinkedList)*/

struct Node
{
    int key, val;
    struct Node *next;
};

struct Node *arr_pt;
int *avail_space_pt;
int *SIZE;



int encode(int key);
void insert(int key, int value);
struct Node *createNode(int key, int value);
void resize(int new_size);



int main(int argc, char *argv[])
{  
    int arr_size = 7;
    SIZE = &arr_size;
    struct Node arr[*SIZE];
    arr_pt = &arr[0];

    insert(5, 8);
    insert(5, 10);

    return 0;
}

int encode(int key)
{
    int index = key % *SIZE;

    return index;
}


// /*To insert key-val pair into the array based on index enconding; */
void insert(int key, int value)
{
    printf("in insert");
    int index;
    struct Node *dummy_arr_pt;


    index = encode(key);
    dummy_arr_pt = arr_pt + index;
    
    if ((dummy_arr_pt) != NULL) {
        struct Node *tmp = dummy_arr_pt;
        if (tmp->key < 0 || tmp->key >= *SIZE) { // the node is dummy node, so we can insert the key-value pair here
            tmp->key = key;
            tmp->val = value;
            tmp->next = NULL;
            return;
        } else {
            while (tmp->next != NULL)
                tmp = tmp->next;
            tmp->next = createNode(key, value);
        }
    } else 
        printf("Error in Array setup");
}

struct Node *createNode(int key, int value)
{
    struct Node *newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->key = key;
    newNode->val = value;
    newNode->next = NULL;

    return newNode;
};

void resize(int new_size)
{
    *SIZE = new_size;
    

}