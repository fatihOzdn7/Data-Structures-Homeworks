#include <stdio.h>

#define V 5 // Toplam düğüm sayısı

// DFS Fonksiyonu: Bir cluster'ın içindeki tüm elemanları gezer
void DFS(int matrix[V][V], int visited[], int startNode) {
    // 1. Şu anki düğümü ziyaret edildi olarak işaretle ve yazdır
    visited[startNode] = 1;
    printf("%d ", startNode);

    // 2. Bu düğümün komşularını gez
    for (int i = 0; i < V; i++) {
        // Eğer bağ varsa (1) VE daha önce gidilmediyse (0)
        if (matrix[startNode][i] == 1 && visited[i] == 0) {
            DFS(matrix, visited, i);
        }
    }
}

// Clusterları Bulan Ana Fonksiyon
void findClusters(int matrix[V][V]) {
    int visited[V];
    
    // Visited dizisini sıfırla
    for (int i = 0; i < V; i++) {
        visited[i] = 0;
    }

    int clusterCount = 0;

    printf("--- Cluster Analizi Basliyor ---\n");

    // Tüm düğümleri kontrol et
    for (int i = 0; i < V; i++) {
        // Eğer düğüme daha önce hiç gidilmediyse, 
        // bu yeni bir ADANIN (Cluster'ın) başlangıcıdır.
        if (visited[i] == 0) {
            clusterCount++;
            printf("Cluster %d: { ", clusterCount);
            
            // Bu düğümden gidilebilecek her şeyi bul ve işaretle
            DFS(matrix, visited, i);
            
            printf("}\n");
        }
    }
    
    printf("Toplam %d adet cluster bulundu.\n", clusterCount);
}



int main() {
    // Örnek Graf Matrisi (5 Düğüm)
    // 0-1-2 birbirine bağlı.
    // 3-4 birbirine bağlı.
    // İki grup arasında köprü yok.
    int matrix[V][V] = {
        // 0  1  2  3  4
        {0, 1, 1, 0, 0}, // 0. Düğüm (1 ve 2 ile bağlı)
        {1, 0, 0, 0, 0}, // 1. Düğüm (0 ile bağlı)
        {1, 0, 0, 0, 0}, // 2. Düğüm (0 ile bağlı)
        {0, 0, 0, 0, 1}, // 3. Düğüm (4 ile bağlı)
        {0, 0, 0, 1, 0}  // 4. Düğüm (3 ile bağlı)
    };

    findClusters(matrix);

    return 0;
}