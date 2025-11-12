#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

Node* createNode(int data) {
    Node *newNode = (Node*) malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

Node* insert(Node *head, int data) {
    Node *newNode = createNode(data);
    if (head == NULL)
        return newNode;
    Node *temp = head;
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = newNode;
    return head;
}

int isCircular(Node *head) {
    if (head == NULL)
        return 0;
    Node *temp = head->next;
    while (temp != NULL && temp != head)
        temp = temp->next;
    return (temp == head);
}

int main() {
    Node *head = NULL;
    int n, data;
    printf("Enter number of nodes: ");
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        printf("Enter element %d: ", i + 1);
        scanf("%d", &data);
        head = insert(head, data);
    }

    if (head != NULL) {
        Node *temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = head;
    }

    if (isCircular(head))
        printf("The linked list IS circular.\n");
    else
        printf("The linked list is NOT circular.\n");

    return 0;
}
