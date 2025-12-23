#include <stdio.h>

// Yardımcı Fonksiyon: İki sayının yerini değiştirir
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// MIN-HEAPIFY (Aşağı Doğru Düzeltme):
// Bir düğümün sırasını bozan durumu düzeltir.
// "Baba çocuklardan küçük olmalıdır" kuralını sağlar.
void minHeapify(int array[], int n, int i) {
    int smallest = i;           // En küçüğü kök (i) olarak varsay
    int left = 2 * i + 1;       // Sol çocuk indeksi
    int right = 2 * i + 2;      // Sağ çocuk indeksi

    // Sol çocuk var mı ve şu anki en küçükten daha mı KÜÇÜK?
    if (left < n && array[left] < array[smallest])
        smallest = left;

    // Sağ çocuk var mı ve şu anki en küçükten daha mı KÜÇÜK?
    if (right < n && array[right] < array[smallest])
        smallest = right;

    // Eğer en küçük eleman kök değilse, yer değiştir ve devam et
    if (smallest != i) {
        swap(&array[i], &array[smallest]);

        // Değişiklik alt ağaçları bozmuş olabilir, tekrar kontrol et
        minHeapify(array, n, smallest);
    }
}

// INSERT (Ekleme):
// Yeni elemanı sona ekler ve yukarı doğru düzeltir.
void insert(int array[], int *n, int newNum) {
    if (*n == 0) {
        array[0] = newNum;
        *n = *n + 1;
    } else {
        array[*n] = newNum;
        *n = *n + 1;
        
        // Yukarı doğru düzeltme (Heapify Up)
        int i = *n - 1;
        
        // Kök'e ulaşana kadar veya babasından KÜÇÜK olduğu sürece yukarı tırman
        // Kural: Çocuk < Baba ise yer değiştirilmeli (Min Heap Kuralı)
        while (i > 0 && array[i] < array[(i - 1) / 2]) {
            swap(&array[i], &array[(i - 1) / 2]);
            i = (i - 1) / 2; // Bir üst basamağa geç
        }
    }
}






// DELETE ROOT (Kökü Silme - Min Heap'te en küçüğü siler):
void deleteRoot(int array[], int *n) {
    if (*n == 0) {
        printf("Heap bos, silinecek eleman yok.\n");
        return;
    }
    
    // 1. Son elemanı kök (en küçük eleman) ile değiştir
    int lastElement = array[*n - 1];
    array[0] = lastElement;
    
    // 2. Boyutu azalt
    *n = *n - 1;

    // 3. Ağacı tekrar Min Heap kuralına uygun hale getir
    minHeapify(array, *n, 0);
}

// Yazdırma Fonksiyonu
void printArray(int array[], int size) {
    for (int i = 0; i < size; ++i)
        printf("%d ", array[i]);
    printf("\n");
}

int main() {
    int array[100];
    int n = 0; // Mevcut eleman sayısı

    // Elemanları ekleyelim
    // Min Heap olduğu için 10 en tepede (kök) kalmalı.
    insert(array, &n, 50);
    insert(array, &n, 30);
    insert(array, &n, 15);
    insert(array, &n, 40);
    insert(array, &n, 10); 

    printf("Min-Heap Dizisi (Ekleme sonrasi): ");
    printArray(array, n);
    // Beklenen Kök: 10

    // Kökü (En küçüğü) silelim
    deleteRoot(array, &n);

    printf("Min-Heap Dizisi (Kok silindikten sonra): ");
    printArray(array, n);
    // Beklenen Yeni Kök: 15 (veya kalanların en küçüğü)

    return 0;
}