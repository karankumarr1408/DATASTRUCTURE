#include <stdio.h>
#include <stdlib.h>

#define SIZE 100  // Total size of array

int *arr;        // Main array to store stack elements
int *top;        // Array to store top of each stack
int *next;       // Array to manage next indices
int freeSpot;    // Index of next free slot

int N;           // Number of stacks

// Initialize N stacks
void initStacks(int numStacks) {
    N = numStacks;
    arr = (int *)malloc(SIZE * sizeof(int));
    top = (int *)malloc(N * sizeof(int));
    next = (int *)malloc(SIZE * sizeof(int));

    for (int i = 0; i < N; i++) top[i] = -1;
    for (int i = 0; i < SIZE - 1; i++) next[i] = i + 1;
    next[SIZE - 1] = -1;

    freeSpot = 0;
}

// Push value to stack number 'sn'
void push(int value, int sn) {
    if (freeSpot == -1) {
        printf("Stack Overflow\n");
        return;
    }

    int index = freeSpot;
    freeSpot = next[index];

    arr[index] = value;
    next[index] = top[sn];
    top[sn] = index;

    printf("Pushed %d to Stack %d\n", value, sn);
}

// Pop value from stack number 'sn'
void pop(int sn) {
    if (top[sn] == -1) {
        printf("Stack %d Underflow\n", sn);
        return;
    }

    int index = top[sn];
    top[sn] = next[index];

    next[index] = freeSpot;
    freeSpot = index;

    printf("Popped %d from Stack %d\n", arr[index], sn);
}

// Display stack 'sn'
void display(int sn) {
    if (top[sn] == -1) {
        printf("Stack %d is empty\n", sn);
        return;
    }

    printf("Stack %d elements: ", sn);
    int i = top[sn];
    while (i != -1) {
        printf("%d ", arr[i]);
        i = next[i];
    }
    printf("\n");
}

int main() {
    int stacks;
    printf("Enter number of stacks: ");
    scanf("%d", &stacks);

    initStacks(stacks);

    push(10, 0);
    push(20, 1);
    push(30, 2);
    push(40, 0);
    push(50, 1);

    display(0);
    display(1);
    display(2);

    pop(0);
    pop(1);
    display(0);
    display(1);

    return 0;
}
