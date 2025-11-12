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

void insertAfter(int key, int data) {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }
    Node *temp = head;
    do {
        if (temp->data == key) {
            Node *newNode = createNode(data);
            newNode->next = temp->next;
            temp->next = newNode;
            printf("Inserted %d after %d.\n", data, key);
            return;
        }
        temp = temp->next;
    } while (temp != head);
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
    if (scanf("%d", &n) != 1) return 0;
    for (i = 0; i < n; i++) {
        printf("Enter element %d: ", i + 1);
        scanf("%d", &data);
        insert(data);
    }
    display();
    printf("Enter the node value after which to insert: ");
    if (scanf("%d", &key) != 1) return 0;
    printf("Enter data to insert: ");
    if (scanf("%d", &data) != 1) return 0;
    insertAfter(key, data);
    display();
    return 0;
}
