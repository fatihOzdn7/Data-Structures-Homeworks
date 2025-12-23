#include <stdio.h>

#define V 5 // Düğüm sayısı

void DFS(int matrix[V][V], int visited[V], int node) {
    visited[node] = 1; // Ziyaret edildi
    printf("%d ", node);

    for (int i = 0; i < V; i++) {
        // Bağlantı var mı ve daha önce gidilmedi mi?
        if (matrix[node][i] == 1 && !visited[i]) {
            DFS(matrix, visited, i); // Derine dal
        }
    }
}