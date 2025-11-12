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

void display(Node *headRef) {
    if (headRef == NULL) {
        printf("List is empty.\n");
        return;
    }
    Node *temp = headRef;
    do {
        printf("%d ", temp->data);
        temp = temp->next;
    } while (temp != headRef);
    printf("\n");
}

void splitCircularList(Node *headRef, Node **firstHalf, Node **secondHalf) {
    Node *slow = headRef, *fast = headRef;
    while (fast->next != headRef && fast->next->next != headRef) {
        slow = slow->next;
        fast = fast->next->next;
    }
    *firstHalf = headRef;
    *secondHalf = slow->next;
    slow->next = *firstHalf;
    if (fast->next->next == headRef)
        fast = fast->next;
    fast->next = *secondHalf;
}

Node* getFirstHalf(Node *headRef) {
    Node *first = NULL, *second = NULL;
    splitCircularList(headRef, &first, &second);
    return first;
}

Node* getSecondHalf(Node *headRef) {
    Node *first = NULL, *second = NULL;
    splitCircularList(headRef, &first, &second);
    return second;
}

int main() {
    int n, data;
    printf("Enter number of nodes: ");
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        printf("Enter element %d: ", i + 1);
        scanf("%d", &data);
        insert(data);
    }
    Node *firstHalf = getFirstHalf(head);
    Node *secondHalf = getSecondHalf(head);
    printf("Original Circular Linked List: ");
    display(head);
    printf("First half: ");
    display(firstHalf);
    printf("Second half: ");
    display(secondHalf);
    return 0;
}
