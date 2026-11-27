#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int value;
    struct Node *next;
    struct Node *prev;
} Node;

int has_cycle(const Node *head) {
    const Node *slow = head;
    const Node *fast = head;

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
    Node *nodes[4];
    for (int index = 0; index < 4; index++) {
        nodes[index] = malloc(sizeof(*nodes[index]));
        if (nodes[index] == NULL) {
            for (int allocated = 0; allocated < index; allocated++) {
                free(nodes[allocated]);
            }
            return 1;
        }
        nodes[index]->value = index + 1;
    }

    for (int index = 0; index < 4; index++) {
        nodes[index]->next = nodes[(index + 1) % 4];
        nodes[index]->prev = nodes[(index + 3) % 4];
    }

    printf("Cycle detected: %s\n", has_cycle(nodes[0]) ? "yes" : "no");
    printf("Complexity: O(n) time and O(1) auxiliary space.\n");

    nodes[3]->next = NULL;
    nodes[0]->prev = NULL;
    for (int index = 0; index < 4; index++) {
        free(nodes[index]);
    }
    return 0;
}
