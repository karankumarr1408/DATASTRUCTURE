#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

Node* newNode(int data) {
    Node* n = (Node*)malloc(sizeof(Node));
    n->data = data;
    n->next = NULL;
    return n;
}

Node* insertEnd(Node* head, int data) {
    Node* n = newNode(data);
    if (!head) return n;
    Node* temp = head;
    while (temp->next) temp = temp->next;
    temp->next = n;
    return head;
}

Node* deleteNode(Node* head, int key) {
    Node *temp = head, *prev = NULL;
    while (temp && temp->data != key) {
        prev = temp;
        temp = temp->next;
    }
    if (!temp) return head;
    if (!prev) head = temp->next;
    else prev->next = temp->next;
    free(temp);
    return head;
}

Node* reverse(Node* head) {
    Node *prev = NULL, *curr = head, *next = NULL;
    while (curr) {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    return prev;
}

Node* merge(Node* a, Node* b) {
    if (!a) return b;
    if (!b) return a;
    if (a->data < b->data) {
        a->next = merge(a->next, b);
        return a;
    } else {
        b->next = merge(a, b->next);
        return b;
    }
}

Node* findMiddle(Node* head) {
    Node *slow = head, *fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

Node* mergeSort(Node* head) {
    if (!head || !head->next) return head;
    Node *slow = head, *fast = head->next;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    Node* mid = slow->next;
    slow->next = NULL;
    Node* left = mergeSort(head);
    Node* right = mergeSort(mid);
    return merge(left, right);
}

int detectLoop(Node* head) {
    Node *slow = head, *fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) return 1;
    }
    return 0;
}

int sumList(Node* head) {
    int sum = 0;
    while (head) {
        sum += head->data;
        head = head->next;
    }
    return sum;
}

void printOddEven(Node* head) {
    printf("Odd: ");
    for (Node* p = head; p; p = p->next)
        if (p->data % 2) printf("%d ", p->data);
    printf("\nEven: ");
    for (Node* p = head; p; p = p->next)
        if (p->data % 2 == 0) printf("%d ", p->data);
    printf("\n");
}

void display(Node* head) {
    for (Node* p = head; p; p = p->next) printf("%d ", p->data);
    printf("\n");
}

int main() {
    Node* head = NULL;

    head = insertEnd(head, 5);
    head = insertEnd(head, 2);
    head = insertEnd(head, 9);
    head = insertEnd(head, 1);
    printf("List: "); display(head);

    head = deleteNode(head, 9);
    printf("After deleting 9: "); display(head);

    printf("Middle node: %d\n", findMiddle(head)->data);

    head = mergeSort(head);
    printf("Sorted list: "); display(head);

    printf("Sum of data: %d\n", sumList(head));

    printOddEven(head);

    head = reverse(head);
    printf("Reversed list: "); display(head);


    printf("Loop detected? %s\n", detectLoop(head) ? "Yes" : "No");

    return 0;
}
