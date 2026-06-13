/* 11 — singly linked list (lec9_4)  *** HIGH YIELD: likely a big problem ***
 * Compile: gcc 11_linked_list.c -o 11 && ./11
 *
 * The Node type is given. Implement the four functions.
 *
 * TODO 1: Node *createNode(int val)         -- malloc, set data, next=NULL, return.
 * TODO 2: Node *push_front(Node *head, int v)-- new node points to old head; return new head.
 * TODO 3: void print_list(Node *head)        -- traverse and print "v -> v -> ... NULL".
 * TODO 4: void free_list(Node *head)         -- free EVERY node (save next first!).
 *
 * In main, push 3,2,1 so the list prints 1 -> 2 -> 3 -> NULL, then free it.
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

/* TODO 1-4 */

int main(void) {
    Node *head = NULL;
    /* head = push_front(head, 3); ... 2 ... 1; print_list(head); free_list(head); */
    return 0;
}
