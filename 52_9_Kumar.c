#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

Node *top = NULL;

void push(int x) {
    Node *n = (Node*)malloc(sizeof(Node));
    n->data = x;
    n->next = top;
    top = n;
}

int isEmpty() { return top == NULL; }

int pop() {
    if (isEmpty()) { printf("Underflow\n"); return -1; }
    Node *t = top;
    int x = t->data;
    top = top->next;
    free(t);
    return x;
}

int peek() { return isEmpty() ? -1 : top->data; }

void display() {
    for (Node *p = top; p; p = p->next) printf("%d ", p->data);
    printf("\n");
}

int main() {
    push(10); push(20); push(30);
    display();
    printf("Popped: %d\n", pop());
    printf("Top: %d\n", peek());
    display();
    return 0;
}

