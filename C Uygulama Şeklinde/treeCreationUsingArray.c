#include <stdio.h>

#define MAX_SIZE 10

// Ağaç yapısını temsil eden dizi
char tree[MAX_SIZE];

// Kök düğümü (root) belirle
void root(char key) {
    if (tree[0] != '\0') {
        printf("Kök zaten mevcut!\n");
    } else {
        tree[0] = key;
    }
}

// Belirtilen ebeveynin soluna ekle
// parent: Ebeveynin dizideki indisi
void set_left(char key, int parent) {
    if (tree[parent] == '\0') {
        printf("%d indisinde ebeveyn yok, %c eklenemez.\n", parent, key);
    } else {
        tree[(parent * 2) + 1] = key;
    }
}

// Belirtilen ebeveynin sağına ekle
void set_right(char key, int parent) {
    if (tree[parent] == '\0') {
        printf("%d indisinde ebeveyn yok, %c eklenemez.\n", parent, key);
    } else {
        tree[(parent * 2) + 2] = key;
    }
}

// Diziyi yazdır (Ağaç görünümü için)
void print_tree() {
    printf("Ağaç Dizisi: ");
    for (int i = 0; i < MAX_SIZE; i++) {
        if (tree[i] != '\0')
            printf("%c ", tree[i]);
        else
            printf("- "); // Boş düğümler için
    }
    printf("\n");
}

int main() {
    // Diziyi başlangıçta boş karakterlerle doldur
    for(int i = 0; i < MAX_SIZE; i++) tree[i] = '\0';

    root('A');            // Kök (index 0)
    set_left('B', 0);     // A'nın solu (index 1)
    set_right('C', 0);    // A'nın sağı (index 2)
    set_left('D', 1);     // B'nin solu (index 3)
    set_right('E', 1);    // B'nin sağı (index 4)
    set_right('F', 2);    // C'nin sağı (index 6 - Sol çocuk boş kalabilir)

    print_tree();

    return 0;
}