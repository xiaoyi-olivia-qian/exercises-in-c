#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>


/*Implment a HashMap in C
Requirements:
1. Key & Value are Integers
2. Support re-sizing (Array size should be Prime numbers)
3. Support collition(use LinkedList)*/
#define SIZE 7

struct Node
{
    int key, val;
    struct Node *next;
};

struct Node *arr_pt;
int *avail_space_pt;
int *arr_size_pt;



int encode(int key);
void insert(int key, int value);
struct Node *createNode(int key, int value);
void insertAtEnd(struct Node** head, int data);



int main(int argc, char *argv[])
{  
    struct Node arr[SIZE];
    arr_pt = &arr[0];
    struct Node *dummy_arr_pt = arr_pt;

    printf("size of arr = %d\n", SIZE);
    printf("address of arr = %p\n", arr_pt);
    printf("address of arr = %p\n", dummy_arr_pt+1);

    insert(5, 8);

    return 0;
}

int encode(int key)
{
    int index = key % SIZE;

    return index;
}


// /*To insert key-val pair into the array based on index enconding; */
void insert(int key, int value)
{
    printf("in insert");
    int index;
    struct Node *dummy_arr_pt = arr_pt, *head;


    index = encode(key);
// *(dummy_arr_pt + index) != NULL
    
    if ((dummy_arr_pt+index) != NULL) {
        struct Node *tmp = dummy_arr_pt + index;
        while (tmp->next != NULL)
            tmp = tmp->next;
        tmp->next = createNode(key, value);
    } else 
        head = dummy_arr_pt+index;
        head = createNode(key, value);

        printf("index = %d; key = %d; val = %d\n", index, head->key, head->val);
}

struct Node *createNode(int key, int value)
{
    struct Node *newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->key = key;
    newNode->val = value;
    newNode->next = NULL;
    return newNode;
};

// // void insertNode(struct Node **head, int key, int value)
// // {
// //     if (*head == NULL) {
// //         *head = createNode(key, value);
// //         return;
// //     }
// //     struct Node *temp = *head;
// //     while (temp->next != NULL) {
// //         temp = temp->next;
// //     }
// //     temp->next = createNode(key, value);
// // }
