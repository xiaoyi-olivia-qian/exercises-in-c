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

struct Node *ARR_HEAD;
int *SIZE;



int encode(int key);
void insert(int key, int value, struct Node *arr_head);
struct Node *createNode(int key, int value);
void resize(int new_size);
void initializeNode(struct Node *node);
void initializeArray(struct Node *node);



int main(int argc, char *argv[])
{  
    int arr_size = 7;
    SIZE = &arr_size;
    struct Node arr[*SIZE]; // Create an array of Node structs with size 7
    ARR_HEAD = &arr[0];
    initializeArray(ARR_HEAD);

    insert(5, 8, ARR_HEAD);
    // insert(5, 10, ARR_HEAD);
    // insert(12, 15, ARR_HEAD);
    resize(11);
    insert(5, 20, ARR_HEAD);

    return 0;
}

int encode(int key)
{
    int index = key % *SIZE;

    return index;
}


// /*To insert key-val pair into the array based on index enconding; */
void insert(int key, int value, struct Node *arr_head)
{
    printf("in insert");
    int index;
    struct Node *dummy_ll_head;


    index = encode(key);
    dummy_ll_head = arr_head + index;
    
    if ((dummy_ll_head) != NULL) {
        struct Node *tmp = dummy_ll_head;
        if (tmp->key == -1) { // the node is dummy node, so we can insert the key-value pair here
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
    struct Node *prev_head = ARR_HEAD;
    struct Node new_arr[new_size];
    int prev_size = *SIZE;
    SIZE = &new_size;
    struct Node *new_arr_head = &new_arr[0];
    initializeArray(new_arr_head);

    for (int i = 0; i < prev_size; i++) {
        struct Node *tmp = prev_head + i;
        while (tmp != NULL) {
            insert(tmp->key, tmp->val, new_arr_head);
            tmp = tmp->next;
        }
    }

    printf("Resized the array to new size: %d\n", *SIZE);
    return;
}

void initializeNode(struct Node *node)
{
    node->key = -1; // Initialize key to -1 to indicate it's a dummy node
    node->val = 0;  // Initialize value to 0
    node->next = NULL; // Initialize next pointer to NULL
}

void initializeArray(struct Node *arr_head)
{
    for (int i = 0; i < *SIZE; i++) {
        initializeNode(arr_head + i);
    }
}