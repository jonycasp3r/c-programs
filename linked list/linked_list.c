#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Node {
    int value;
    struct Node* next;
} Node;

Node* head = NULL;


int size(void) {
    int count = 0;
    Node* current = head;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}

_Bool push(int entry) {
    struct Node *new_node = (struct Node*) malloc(sizeof(struct Node));
    if (new_node == NULL) {
        return false;
    }
    new_node->value = entry;
    new_node->next = NULL;

    if (head == NULL) {
        head = new_node;
        return true;
    }

    struct Node *current = head;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = new_node;
    return true;
}

int pop(void) {
    if (head == NULL) {
        return -1;
    }
    Node* temp = head;
    int value = temp->value;
    head = head->next;
    free(temp);
    return value;
}

_Bool insert(int entry) {
    Node* new_node = (Node*) malloc(sizeof(Node));
    if (new_node == NULL) {
        return false;
    }
    new_node->value = entry;
    new_node->next = NULL;

    if (head == NULL) {
        // The queue is empty, make the new node the head
        head = new_node;
        return true;
    }

    if (entry >= head->value) {
        // The new node is the new head
        new_node->next = head;
        head = new_node;
        return true;
    }

    Node* current = head;
    Node* prev = NULL;
    while (current != NULL && entry < current->value) {
        prev = current;
        current = current->next;
    }

    // Insert the new node after prev and before current
    prev->next = new_node;
    new_node->next = current;
    return true;
}

_Bool erase(int entry) {
    if (head == NULL) {
        return false;
    }

    _Bool deleted = false;
    Node* current = head;
    Node* prev = NULL;

    while (current != NULL) {
        if (current->value == entry) {
            Node* temp = current;
            if (prev == NULL) {
                // The head needs to be deleted
                head = current->next;
                current = head;
            } else {
                prev->next = current->next;
                current = prev->next;
            }
            free(temp);
            deleted = true;
        } else {
            prev = current;
            current = current->next;
        }
    }

    return deleted;
}

int getEntry(int idx) {
    if (idx < 0 || idx >= size()) {
        return -1;
    }
    Node* current = head;
    for (int i = 0; i < idx; i++) {
        current = current->next;
    }
    return current->value;
}

void clear() {
    Node* current = head;
    while (current != NULL) {
        Node* temp = current;
        current = current->next;
        free(temp);
    }
    head = NULL;
}