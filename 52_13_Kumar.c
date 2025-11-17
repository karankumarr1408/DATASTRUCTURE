#include <stdio.h>
#include <stdlib.h>

typedef struct DNode {
    int data;
    struct DNode *prev, *next;
} DNode;

// Utility: create new node
DNode* newNode(int data) {
    DNode* n = (DNode*)malloc(sizeof(DNode));
    n->data = data;
    n->prev = n->next = NULL;
    return n;
}

// Insert at end
DNode* insertEnd(DNode* head, int data) {
    DNode* n = newNode(data);
    if (!head) return n;
    DNode* temp = head;
    while (temp->next) temp = temp->next;
    temp->next = n;
    n->prev = temp;
    return head;
}

// Delete by value
DNode* deleteNode(DNode* head, int key) {
    DNode* temp = head;
    while (temp && temp->data != key) temp = temp->next;
    if (!temp) return head;
    if (temp->prev) temp->prev->next = temp->next;
    else head = temp->next;
    if (temp->next) temp->next->prev = temp->prev;
    free(temp);
    return head;
}

// Reverse list
DNode* reverse(DNode* head) {
    DNode *curr = head, *temp = NULL;
    while (curr) {
        temp = curr->prev;
        curr->prev = curr->next;
        curr->next = temp;
        head = curr;
        curr = curr->prev;
    }
    return head;
}

// Find middle node
DNode* findMiddle(DNode* head) {
    DNode *slow = head, *fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

// Merge two sorted lists
DNode* merge(DNode* a, DNode* b) {
    if (!a) return b;
    if (!b) return a;
    if (a->data < b->data) {
        a->next = merge(a->next, b);
        if (a->next) a->next->prev = a;
        return a;
    } else {
        b->next = merge(a, b->next);
        if (b->next) b->next->prev = b;
        return b;
    }
}

// Sort list using merge sort
DNode* mergeSort(DNode* head) {
    if (!head || !head->next) return head;
    DNode *slow = head, *fast = head->next;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    DNode* mid = slow->next;
    slow->next = NULL;
    if (mid) mid->prev = NULL;
    DNode* left = mergeSort(head);
    DNode* right = mergeSort(mid);
    return merge(left, right);
}

// Detect loop (Floyd’s cycle detection)
int detectLoop(DNode* head) {
    DNode *slow = head, *fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) return 1;
    }
    return 0;
}

// Sum of data
int sumList(DNode* head) {
    int sum = 0;
    while (head) {
        sum += head->data;
        head = head->next;
    }
    return sum;
}

// Print odd and even data separately
void printOddEven(DNode* head) {
    printf("Odd: ");
    for (DNode* p = head; p; p = p->next)
        if (p->data % 2) printf("%d ", p->data);
    printf("\nEven: ");
    for (DNode* p = head; p; p = p->next)
        if (p->data % 2 == 0) printf("%d ", p->data);
    printf("\n");
}

// Display list
void display(DNode* head) {
    for (DNode* p = head; p; p = p->next) printf("%d ", p->data);
    printf("\n");
}

int main() {
    DNode* head = NULL;

    // Creation + insertion
    head = insertEnd(head, 5);
    head = insertEnd(head, 2);
    head = insertEnd(head, 9);
    head = insertEnd(head, 1);
    printf("DLL: "); display(head);

    // Deletion
    head = deleteNode(head, 9);
    printf("After deleting 9: "); display(head);

    // Middle
    printf("Middle node: %d\n", findMiddle(head)->data);

    // Sorting
    head = mergeSort(head);
    printf("Sorted DLL: "); display(head);

    // Sum
    printf("Sum of data: %d\n", sumList(head));

    // Odd/Even
    printOddEven(head);

    // Reverse
    head = reverse(head);
    printf("Reversed DLL: "); display(head);

    // Detect loop (optional test)
    printf("Loop detected? %s\n", detectLoop(head) ? "Yes" : "No");

    return 0;
}
