#include <stdio.h>
#include <stdlib.h>

struct Node {
    int vertex;
    struct Node* next;
};

struct Graph {
    int numVertices;
    struct Node** adjList;
    int* visited;
};


struct Node* createNode(int v) {
    struct Node* newNode = malloc(sizeof(struct Node));
    newNode->vertex = v;
    newNode->next = NULL;
    return newNode;
}


struct Graph* createGraph(int vertices) {
    struct Graph* graph = malloc(sizeof(struct Graph));
    graph->numVertices = vertices;
    graph->adjList = malloc(vertices * sizeof(struct Node*));
    graph->visited = malloc(vertices * sizeof(int));

    for (int i = 0; i < vertices; i++) {
        graph->adjList[i] = NULL;
        graph->visited[i] = 0;
    }

    return graph;
}


void addEdge(struct Graph* graph, int src, int dest) {
    struct Node* newNode = createNode(dest);
    newNode->next = graph->adjList[src];
    graph->adjList[src] = newNode;

    newNode = createNode(src);
    newNode->next = graph->adjList[dest];
    graph->adjList[dest] = newNode;
}


void BFS(struct Graph* graph, int start) {
    int queue[1000], front = 0, rear = 0;

    for (int i = 0; i < graph->numVertices; i++)
        graph->visited[i] = 0;

    graph->visited[start] = 1;
    queue[rear++] = start;

    printf("\nBFS Traversal: ");

    while (front < rear) {
        int v = queue[front++];
        printf("%d ", v);

        struct Node* temp = graph->adjList[v];
        while (temp) {
            int adj = temp->vertex;
            if (!graph->visited[adj]) {
                graph->visited[adj] = 1;
                queue[rear++] = adj;
            }
            temp = temp->next;
        }
    }
}


void DFSUtil(struct Graph* graph, int vertex) {
    graph->visited[vertex] = 1;
    printf("%d ", vertex);

    struct Node* temp = graph->adjList[vertex];
    while (temp != NULL) {
        int adj = temp->vertex;
        if (!graph->visited[adj]) {
            DFSUtil(graph, adj);
        }
        temp = temp->next;
    }
}


void DFS(struct Graph* graph, int start) {
    for (int i = 0; i < graph->numVertices; i++)
        graph->visited[i] = 0;

    printf("\nDFS Traversal: ");
    DFSUtil(graph, start);
}

int main() {
    int vertices, edges, src, dest, start;

    printf("Enter number of vertices: ");
    scanf("%d", &vertices);

    struct Graph* graph = createGraph(vertices);

    printf("Enter number of edges: ");
    scanf("%d", &edges);

    printf("Enter edges (src dest):\n");
    for (int i = 0; i < edges; i++) {
        scanf("%d %d", &src, &dest);
        addEdge(graph, src, dest);
    }

    printf("Enter starting vertex: ");
    scanf("%d", &start);

    BFS(graph, start);
    DFS(graph, start);

    return 0;
}

