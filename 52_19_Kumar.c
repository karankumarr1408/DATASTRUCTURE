#include <stdio.h>
#include <stdlib.h>

#define MAX 100

struct Node {
    int vertex;
    struct Node* next;
};

struct Graph {
    int V;
    struct Node* adj[MAX];
};

struct Node* createNode(int v) {
    struct Node* newnode = malloc(sizeof(struct Node));
    newnode->vertex = v;
    newnode->next = NULL;
    return newnode;
}

struct Graph* createGraph(int V) {
    struct Graph* g = malloc(sizeof(struct Graph));
    g->V = V;
    for (int i = 0; i < V; i++)
        g->adj[i] = NULL;
    return g;
}

void addEdge(struct Graph* g, int u, int v) {
    struct Node* temp = createNode(v);
    temp->next = g->adj[u];
    g->adj[u] = temp;

    temp = createNode(u);
    temp->next = g->adj[v];
    g->adj[v] = temp;
}

int visited[MAX], disc[MAX], low[MAX], parent[MAX], timeDFS;
int articulationFound = 0;

void DFS(struct Graph* g, int u) {
    visited[u] = 1;
    disc[u] = low[u] = ++timeDFS;
    int children = 0;

    struct Node* temp = g->adj[u];
    while (temp != NULL) {
        int v = temp->vertex;

        if (!visited[v]) {
            children++;
            parent[v] = u;
            DFS(g, v);

            low[u] = (low[v] < low[u]) ? low[v] : low[u];


            if (parent[u] == -1 && children > 1)
                articulationFound = 1;

            if (parent[u] != -1 && low[v] >= disc[u])
                articulationFound = 1;
        }
        else if (v != parent[u]) {

            if (disc[v] < low[u])
                low[u] = disc[v];
        }

        temp = temp->next;
    }
}

int isConnected(struct Graph* g) {
    for (int i = 0; i < g->V; i++)
        visited[i] = 0;

    DFS(g, 0);

    for (int i = 0; i < g->V; i++)
        if (!visited[i])
            return 0;

    return 1;
}

int main() {
    int V, E, u, v;
    printf("Enter number of vertices: ");
    scanf("%d", &V);

    struct Graph* g = createGraph(V);

    printf("Enter number of edges: ");
    scanf("%d", &E);

    printf("Enter edges (u v):\n");
    for (int i = 0; i < E; i++) {
        scanf("%d %d", &u, &v);
        addEdge(g, u, v);
    }

    for (int i = 0; i < V; i++) {
        visited[i] = 0;
        parent[i] = -1;
    }

    timeDFS = 0;
    articulationFound = 0;


    if (!isConnected(g)) {
        printf("\nGraph is NOT Biconnected (It is not connected)\n");
        return 0;
    }


    if (articulationFound)
        printf("\nGraph is NOT Biconnected (Articulation point found)\n");
    else
        printf("\nGraph IS Biconnected\n");

    return 0;
}
