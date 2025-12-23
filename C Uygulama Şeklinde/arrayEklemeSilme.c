#include <stdio.h>

// Diziyi Yazdırma Fonksiyonu
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// EKLEME FONKSİYONU (Sağa Kaydırma)
// pos: Eklenecek indeks (0'dan başlar)
// val: Eklenecek değer
void insertElement(int arr[], int *n, int capacity, int pos, int val) {
    // 1. Kapasite kontrolü
    if (*n >= capacity) {
        printf("Dizi dolu! Ekleme yapilamaz.\n");
        return;
    }

    // 2. Geçersiz indeks kontrolü
    if (pos < 0 || pos > *n) {
        printf("Gecersiz konum!\n");
        return;
    }

    // 3. KAYDIRMA İŞLEMİ (Sondan başla, eklenecek yere kadar sağa it)
    // i = *n diyerek boş olan son kutudan başlıyoruz
    for (int i = *n; i > pos; i--) {
        arr[i] = arr[i - 1];
    }

    // 4. Boşalan yere değeri koy
    arr[pos] = val;

    // 5. Eleman sayısını artır
    (*n)++;
}

// SİLME FONKSİYONU (Sola Kaydırma)
// pos: Silinecek indeks
void deleteElement(int arr[], int *n, int pos) {
    // 1. Liste boş mu veya indeks hatalı mı?
    if (*n == 0 || pos < 0 || pos >= *n) {
        printf("Silinecek eleman yok veya gecersiz konum.\n");
        return;
    }

    // Silinen elemanı göstermek istersen:
    // int deleted = arr[pos];

    // 2. KAYDIRMA İŞLEMİ (Silinen yerden başla, sona kadar sola çek)
    for (int i = pos; i < *n - 1; i++) {
        arr[i] = arr[i + 1]; // Sağdakini sola kopyala
    }


    // 3. Eleman sayısını azalt (Son eleman artık "görünmez" olur)
    (*n)--;
}

int main() {
    int capacity = 10;
    int arr[10] = {10, 20, 30, 40, 50}; // Kapasite 10, şu an 5 eleman var
    int n = 5; // Mevcut eleman sayısı

    printf("Baslangic Dizisi: ");
    printArray(arr, n);

    // --- EKLEME TESTİ ---
    // 2. indekse (30'un olduğu yere) 25 ekleyelim.
    // Beklenen: 10 20 25 30 40 50
    printf("\n2. indekse 25 ekleniyor...\n");
    insertElement(arr, &n, capacity, 2, 25);
    printArray(arr, n);

    // --- SİLME TESTİ ---
    // 0. indeksi (10) silelim.
    // Beklenen: 20 25 30 40 50
    printf("\n0. indeks (bastan) siliniyor...\n");
    deleteElement(arr, &n, 0);
    printArray(arr, n);

    return 0;
}