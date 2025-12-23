#include <stdio.h>

// Yardımcı Fonksiyon: İki sayının yerini değiştirir
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// HEAPIFY (Aşağı Doğru Düzeltme):
// Bir düğümün sırasını bozan durumu düzeltir.
// Genellikle silme işleminden sonra çağrılır.
void heapify(int array[], int n, int i) {
    int largest = i;            // En büyüğü kök (i) olarak varsay
    int left = 2 * i + 1;       // Sol çocuk indeksi formülü
    int right = 2 * i + 2;      // Sağ çocuk indeksi formülü

    // Sol çocuk var mı ve kökten büyük mü?
    if (left < n && array[left] > array[largest])
        largest = left;

    // Sağ çocuk var mı ve şu anki en büyükten daha mı büyük?
    if (right < n && array[right] > array[largest])
        largest = right;

    // Eğer en büyük eleman kök değilse, yer değiştir ve devam et
    if (largest != i) {
        swap(&array[i], &array[largest]);

        // Değişiklik alt ağaçları bozmuş olabilir, tekrar kontrol et (Recursion)
        heapify(array, n, largest);
    }
}

// INSERT (Ekleme):
// Yeni elemanı sona ekler ve yukarı doğru (Bubble Up) düzeltir.
void insert(int array[], int *n, int newNum) {
    if (*n == 0) {
        array[0] = newNum;
        *n = *n + 1;
    } else {
        array[*n] = newNum;
        *n = *n + 1;
        
        // Yukarı doğru düzeltme (Heapify Up)
        // Son eklenen elemanın indisi
        int i = *n - 1;
        
        // Kök'e ulaşana kadar veya babasından büyük olduğu sürece yukarı tırman
        // Parent formülü: (i - 1) / 2
        while (i > 0 && array[(i - 1) / 2] < array[i]) {
            swap(&array[i], &array[(i - 1) / 2]);
            i = (i - 1) / 2; // Bir üst basamağa geç
        }
    }
}
// DELETE ROOT (Kökü Silme):
// Kökü siler, son elemanı başa alır ve aşağı doğru (Heapify) düzeltir.
void deleteRoot(int array[], int *n) {
    if (*n == 0) {
        printf("Heap bos, silinecek eleman yok.\n");
        return;
    }
    
    // 1. Son elemanı kök ile değiştir
    int lastElement = array[*n - 1];
    array[0] = lastElement;
    
    // 2. Boyutu azalt
    *n = *n - 1;

    // 3. Ağacı tekrar Max Heap kuralına uygun hale getir
    heapify(array, *n, 0);
}

// Yazdırma Fonksiyonu
void printArray(int array[], int size) {
    for (int i = 0; i < size; ++i)
        printf("%d ", array[i]);
    printf("\n");
}

int main() {
    // Maksimum 100 elemanlık bir heap dizisi
    int array[100];
    int n = 0; // Mevcut eleman sayısı

    // Elemanları ekleyelim
    insert(array, &n, 10);
    insert(array, &n, 40);
    insert(array, &n, 15);
    insert(array, &n, 30);
    insert(array, &n, 50);

    printf("Max-Heap Dizisi (Ekleme sonrasi): ");
    printArray(array, n);
    // Beklenen: 50 en başta olmalı (Kök)

    // Kökü (En büyüğü) silelim
    deleteRoot(array, &n);

    printf("Max-Heap Dizisi (Kok silindikten sonra): ");
    printArray(array, n);

    return 0;
}