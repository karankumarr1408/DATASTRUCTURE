#include <stdio.h>
#include <stdlib.h>

typedef struct Node { int data; struct Node *next; } Node;

Node *front = NULL, *rear = NULL;

int isEmpty() { return front == NULL; }

void enqueue(int x) {
    Node *n = (Node*)malloc(sizeof(Node));
    n->data = x; n->next = NULL;
    if (rear == NULL) front = rear = n;
    else { rear->next = n; rear = n; }
}

int dequeue() {
    if (isEmpty()) { printf("Underflow\n"); return -1; }
    Node *t = front; int x = t->data;
    front = front->next; if (front == NULL) rear = NULL;
    free(t); return x;
}

void display() {
    for (Node *p=front; p; p=p->next) printf("%d ", p->data);
    printf("\n");
}

int main() {
    enqueue(1); enqueue(2); enqueue(3);
    display();
    printf("Dequeued: %d\n", dequeue());
    display();
    return 0;
}

