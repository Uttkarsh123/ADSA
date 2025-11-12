#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* next;
    struct Node* prev;
} Node;

Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    newNode->prev = NULL;
    return newNode;
}

Node* insert(Node* head, int data) {
    Node* newNode = createNode(data);
    if (head == NULL) {
        return newNode;
    }
    Node* temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
    newNode->prev = temp;
    return head;
}

void displayList(Node* head) {
    if (head == NULL) {
        printf("The list is empty!\n");
        return;
    }
    Node* temp = head;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int length(Node* head) {
    int len = 0;
    Node* temp = head;
    while (temp != NULL) {
        len++;
        temp = temp->next;
    }
    return len;
}

Node* findMiddle(Node* head) {
    int len = length(head);
    if (len == 0) {
        return NULL;
    }
    int midIndex = len / 2;
    Node* temp = head;
    for (int i = 0; i < midIndex; i++) {
        temp = temp->next;
    }
    return temp;
}

int main() {
    Node* head = NULL;
    int data;

    printf("Enter the elements for the list (enter -1 to stop):\n");

    while (1) {
        printf("Enter data: ");
        scanf("%d", &data);

        if (data == -1) {
            break;
        }

        head = insert(head, data);
    }

    printf("\nList: ");
    displayList(head);

    int len = length(head);
    printf("Length of the list: %d\n", len);

    Node* middleNode = findMiddle(head);
    if (middleNode != NULL) {
        printf("Middle node data: %d\n", middleNode->data);
    } else {
        printf("The list is empty, no middle node.\n");
    }

    return 0;
}
