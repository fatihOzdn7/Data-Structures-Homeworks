#include <stdio.h>

int main() {
    // 1. Örnek bir "Dense" (Normal) Matris tanımlayalım
    // 4x5 boyutunda, çoğu elemanı 0
    int normalMatris[4][5] = {
        {0, 0, 3, 0, 4},
        {0, 0, 5, 7, 0},
        {0, 0, 0, 0, 0},
        {0, 2, 6, 0, 0}
    };

    // 2. Sıfır olmayan eleman sayısını bulalım
    int nonZeroCount = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 5; j++) {
            if (normalMatris[i][j] != 0) {
                nonZeroCount++;
            }
        }
    }

    // 3. Sparse Matris'i oluşturacak diziyi tanımlayalım
   
    int sparseMatrix[nonZeroCount + 1][3];

    // İlk satıra (Header) meta verileri ekle
    sparseMatrix[0][0] = 4;            // Toplam Satır Sayısı
    sparseMatrix[0][1] = 5;            // Toplam Sütun Sayısı
    sparseMatrix[0][2] = nonZeroCount; // Toplam Dolu Eleman Sayısı

    // 4. Dönüşüm İşlemi: Verileri aktar
    int k = 1; // sparseMatrix'in 1. indeksinden (header sonrası) başla
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 5; j++) {
            if (normalMatris[i][j] != 0) {
                sparseMatrix[k][0] = i;           // Satır İndeksi
                sparseMatrix[k][1] = j;           // Sütun İndeksi
                sparseMatrix[k][2] = normalMatris[i][j]; // Değer
                k++;
            }
        }
    }
    // 5. Sonucu Yazdıralım
    printf("Sparse Matris (Triplet Format):\n");
    printf("Satir\tSutun\tDeger\n");
    printf("---------------------\n");
    
    for (int i = 0; i < nonZeroCount + 1; i++) {
        if(i == 0) printf("(Meta Veri: %d satir, %d sutun, %d eleman)\n", sparseMatrix[i][0], sparseMatrix[i][1], sparseMatrix[i][2]);
        else printf("%d\t%d\t%d\n", sparseMatrix[i][0], sparseMatrix[i][1], sparseMatrix[i][2]);
    }

    return 0;
}