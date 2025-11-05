#include <stdio.h>
#include <limits.h>
#include <stdbool.h>

#define MAXV 100

int minDistance(int dist[], bool sptSet[], int V) {
    int min = INT_MAX, min_index = -1;
    for (int v=0; v<V; v++) if (!sptSet[v] && dist[v] <= min) { min = dist[v]; min_index = v; }
    return min_index;
}

void printPath(int parent[], int j) {
    if (parent[j] == -1) { printf("%d", j); return; }
    printPath(parent, parent[j]);
    printf(" -> %d", j);
}

void dijkstra(int graph[][MAXV], int V, int src) {
    int dist[V], parent[V]; bool sptSet[V];
    for (int i=0;i<V;i++) { dist[i]=INT_MAX; sptSet[i]=false; parent[i]=-1; }
    dist[src]=0;
    for (int count=0; count<V-1; count++) {
        int u = minDistance(dist, sptSet, V);
        if (u==-1) break;
        sptSet[u]=true;
        for (int v=0; v<V; v++)
            if (!sptSet[v] && graph[u][v] && dist[u]!=INT_MAX && dist[u]+graph[u][v] < dist[v]) {
                parent[v]=u; dist[v]=dist[u]+graph[u][v];
            }
    }
    for (int i=0;i<V;i++) {
        printf("Vertex %d Distance: %d Path: ", i, dist[i]);
        printPath(parent, i); printf("\n");
    }
}

int main(void) {
    int V;
    printf("Enter number of vertices: "); if (scanf("%d", &V)!=1) return 0;
    int graph[MAXV][MAXV];
    printf("Enter adjacency matrix (0 for no edge):\n");
    for (int i=0;i<V;i++) for (int j=0;j<V;j++) scanf("%d",&graph[i][j]);
    int src; printf("Enter source vertex index (0-based): "); scanf("%d",&src);
    dijkstra(graph, V, src);
    return 0;
}
