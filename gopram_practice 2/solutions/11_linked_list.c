#include <stdio.h>
#include <stdlib.h>
typedef struct Node { int data; struct Node *next; } Node;

Node *createNode(int val) {
    Node *n = malloc(sizeof(Node));
    if (n == NULL) return NULL;
    n->data = val;
    n->next = NULL;
    return n;
}
Node *push_front(Node *head, int v) {
    Node *n = createNode(v);
    n->next = head;
    return n;
}
void print_list(Node *head) {
    for (Node *cur = head; cur != NULL; cur = cur->next)
        printf("%d -> ", cur->data);
    printf("NULL\n");
}
void free_list(Node *head) {
    while (head != NULL) {
        Node *next = head->next;   /* save BEFORE freeing */
        free(head);
        head = next;
    }
}
int main(void) {
    Node *head = NULL;
    head = push_front(head, 3);
    head = push_front(head, 2);
    head = push_front(head, 1);
    print_list(head);              /* 1 -> 2 -> 3 -> NULL */
    free_list(head);
    return 0;
}
