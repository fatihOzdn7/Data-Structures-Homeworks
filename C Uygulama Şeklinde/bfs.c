#include <stdio.h>

#define V 5

void BFS(int matrix[V][V], int startNode) {
    int visited[V] = {0};
    int queue[V];
    int front = 0, rear = 0;

    // Başlangıç düğümünü işaretle ve kuyruğa ekle
    visited[startNode] = 1;
    queue[rear++] = startNode;

    printf("BFS Sirasi: ");

    while (front < rear) {
        int currentNode = queue[front++]; // Kuyruktan çıkar
        printf("%d ", currentNode);

        // Komşularını tara
        for (int i = 0; i < V; i++) {
            if (matrix[currentNode][i] == 1 && !visited[i]) {
                visited[i] = 1;
                queue[rear++] = i; // Kuyruğa ekle
            }
        }
    }
    printf("\n");
}