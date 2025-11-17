#include <stdio.h>
#include <stdlib.h>

#define MAX 100

struct Node {
    int vertex;
    struct Node* next;
};

struct Node* adj[MAX];
int indegree[MAX];
int n;


struct Node* createNode(int v) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->vertex = v;
    newNode->next = NULL;
    return newNode;
}


void addEdge(int u, int v) {
    struct Node* newNode = createNode(v);
    newNode->next = adj[u];
    adj[u] = newNode;

    indegree[v]++;
}


void topologicalSort() {
    int queue[MAX], front = 0, rear = 0;
    int topo[MAX], idx = 0;


    for (int i = 0; i < n; i++) {
        if (indegree[i] == 0)
            queue[rear++] = i;
    }

    while (front < rear) {
        int u = queue[front++];
        topo[idx++] = u;

        struct Node* temp = adj[u];
        while (temp != NULL) {
            int v = temp->vertex;
            indegree[v]--;

            if (indegree[v] == 0)
                queue[rear++] = v;

            temp = temp->next;
        }
    }

    if (idx != n) {
        printf("\nGraph has a cycle! Topological sorting not possible.\n");
        return;
    }

    printf("\nTopological Sort Order: ");
    for (int i = 0; i < idx; i++)
        printf("%d ", topo[i]);
    printf("\n");
}

int main() {
    int e, u, v;

    printf("Enter number of vertices: ");
    scanf("%d", &n);


    for (int i = 0; i < n; i++) {
        adj[i] = NULL;
        indegree[i] = 0;
    }

    printf("Enter number of edges: ");
    scanf("%d", &e);

    printf("Enter directed edges (u v means u -> v):\n");
    for (int i = 0; i < e; i++) {
        scanf("%d %d", &u, &v);
        addEdge(u, v);
    }

    topologicalSort();

    return 0;
}

