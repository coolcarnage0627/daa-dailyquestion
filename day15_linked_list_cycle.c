#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int value;
    struct Node *next;
} Node;

int has_cycle(Node *head) {
    Node *slow = head;
    Node *fast = head;

    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) {
            return 1;
        }
    }
    return 0;
}

int main(void) {
    Node *first = malloc(sizeof(*first));
    Node *second = malloc(sizeof(*second));
    Node *third = malloc(sizeof(*third));
    if (first == NULL || second == NULL || third == NULL) {
        free(first);
        free(second);
        free(third);
        return 1;
    }

    first->value = 1;
    second->value = 2;
    third->value = 3;
    first->next = second;
    second->next = third;
    third->next = second;

    printf("Cycle detected: %s\n", has_cycle(first) ? "yes" : "no");
    printf("Complexity: O(n) time and O(1) extra space.\n");

    free(first);
    free(second);
    free(third);
    return 0;
}