#include <stdio.h>
#define MAX 100

int arr[MAX];
int front1 = -1, rear1 = -1;
int front2 = MAX, rear2 = MAX;

void enqueue1(int value) {
    if (rear1 + 1 == rear2) {
        printf("Queue Overflow\n");
        return;
    }
    if (front1 == -1) front1 = 0;
    arr[++rear1] = value;
    printf("Enqueued %d to Queue 1\n", value);
}

void enqueue2(int value) {
    if (rear2 - 1 == rear1) {
        printf("Queue Overflow\n");
        return;
    }
    if (front2 == MAX) front2 = MAX - 1;
    arr[--rear2] = value;
    printf("Enqueued %d to Queue 2\n", value);
}

void dequeue1() {
    if (front1 == -1 || front1 > rear1) {
        printf("Queue 1 Underflow\n");
        return;
    }
    printf("Dequeued %d from Queue 1\n", arr[front1++]);
    if (front1 > rear1) front1 = rear1 = -1;
}

void dequeue2() {
    if (front2 == MAX || front2 < rear2) {
        printf("Queue 2 Underflow\n");
        return;
    }
    printf("Dequeued %d from Queue 2\n", arr[front2--]);
    if (front2 < rear2) front2 = rear2 = MAX;
}

void display1() {
    if (front1 == -1) {
        printf("Queue 1 is empty\n");
        return;
    }
    printf("Queue 1: ");
    for (int i = front1; i <= rear1; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void display2() {
    if (front2 == MAX) {
        printf("Queue 2 is empty\n");
        return;
    }
    printf("Queue 2: ");
    for (int i = front2; i >= rear2; i--) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    enqueue1(10);
    enqueue1(20);
    enqueue2(100);
    enqueue2(200);

    display1();
    display2();

    dequeue1();
    dequeue2();

    display1();
    display2();

    return 0;
}

