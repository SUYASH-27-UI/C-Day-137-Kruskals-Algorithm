
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

typedef struct {
    int source;
    int destination;
    int weight;
} Edge;

int parent[MAX];

int compare(const void *a, const void *b) {
    Edge *e1 = (Edge *)a;
    Edge *e2 = (Edge *)b;

    return e1->weight - e2->weight;
}

int find(int vertex) {
    if (parent[vertex] != vertex)
        parent[vertex] = find(parent[vertex]);

    return parent[vertex];
}

void unionSets(int a, int b) {
    int rootA = find(a);
    int rootB = find(b);

    parent[rootB] = rootA;
}

int main() {
    int vertices, edges;
    Edge graph[MAX];

    printf("Enter number of vertices: ");
    scanf("%d", &vertices);

    printf("Enter number of edges: ");
    scanf("%d", &edges);

    if (vertices < 1 || vertices >= MAX ||
        edges < 0 || edges > MAX) {
        printf("Invalid graph size.\n");
        return 1;
    }

    printf("\nEnter source destination weight:\n");

    for (int i = 0; i < edges; i++) {
        scanf("%d %d %d",
              &graph[i].source,
              &graph[i].destination,
              &graph[i].weight);

        if (graph[i].source < 0 ||
            graph[i].source >= vertices ||
            graph[i].destination < 0 ||
            graph[i].destination >= vertices ||
            graph[i].weight < 0) {
            printf("Invalid edge data.\n");
            return 1;
        }
    }

    for (int i = 0; i < vertices; i++)
        parent[i] = i;

    qsort(graph, edges, sizeof(Edge), compare);

    int totalCost = 0;
    int selected = 0;

    printf("\nMinimum Spanning Tree:\n");

    for (int i = 0; i < edges && selected < vertices - 1; i++) {
        int u = graph[i].source;
        int v = graph[i].destination;

        if (find(u) != find(v)) {
            printf("%d - %d : %d\n",
                   u, v, graph[i].weight);

            unionSets(u, v);

            totalCost += graph[i].weight;
            selected++;
        }
    }

    if (selected != vertices - 1) {
        printf("\nGraph is disconnected. MST not possible.\n");
    } else {
        printf("\nMinimum Total Cost: %d\n", totalCost);
    }

    return 0;
}
