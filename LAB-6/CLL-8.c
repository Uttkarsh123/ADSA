#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

Node *head = NULL;

Node* createNode(int data) {
    Node *newNode = (Node*) malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void insert(int data) {
    Node *newNode = createNode(data);
    if (head == NULL) {
        head = newNode;
        head->next = head;
        return;
    }
    Node *temp = head;
    while (temp->next != head)
        temp = temp->next;
    temp->next = newNode;
    newNode->next = head;
}

void deleteNode(int key) {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }

    Node *curr = head, *prev = NULL;

    // Case 1: Only one node
    if (head->next == head && head->data == key) {
        free(head);
        head = NULL;
        printf("Deleted %d (list is now empty).\n", key);
        return;
    }

    // Case 2: Head node needs to be deleted
    if (head->data == key) {
        Node *last = head;
        while (last->next != head)
            last = last->next;
        last->next = head->next;
        Node *temp = head;
        head = head->next;
        free(temp);
        printf("Deleted %d from list.\n", key);
        return;
    }

    // Case 3: Delete non-head node
    do {
        prev = curr;
        curr = curr->next;
        if (curr->data == key) {
            prev->next = curr->next;
            free(curr);
            printf("Deleted %d from list.\n", key);
            return;
        }
    } while (curr != head);

    printf("Node with value %d not found.\n", key);
}

void display() {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }
    Node *temp = head;
    printf("Circular Linked List: ");
    do {
        printf("%d ", temp->data);
        temp = temp->next;
    } while (temp != head);
    printf("\n");
}

int main() {
    int n, data, key, i;
    printf("Enter number of initial elements: ");
    scanf("%d", &n);
    for (i = 0; i < n; i++) {
        printf("Enter element %d: ", i + 1);
        scanf("%d", &data);
        insert(data);
    }

    display();

    printf("Enter the value to delete: ");
    scanf("%d", &key);
    deleteNode(key);

    display();

    return 0;
}
