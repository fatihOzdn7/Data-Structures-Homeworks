#include <stdio.h>
#include <stdlib.h>

// Düğüm Yapısı
struct Node {
    int data;
    struct Node* next;
};

// Yardımcı: Yeni Düğüm Oluşturma
struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

// 1. TRAVERSAL (Gezinme ve Yazdırma)
void printList(struct Node* head) {
    struct Node* temp = head;
    
    if (head == NULL) {
        printf("Liste bos.\n");
        return;
    }

    printf("Liste: ");
    
    // Do-While kullanıyoruz çünkü başta zaten temp == head.
    // While kullanırsak döngü hiç başlamaz.
    do {
        printf("%d -> ", temp->data);
        temp = temp->next;
    } while (temp != head);
    
    printf("(Basa dondu: %d)\n", head->data);
}

// Listeye Eleman Ekleme (Sona Ekleme - Listeyi oluşturmak için)
void append(struct Node** head_ref, int data) {
    struct Node* newNode = createNode(data);
    struct Node* temp = *head_ref;

    // Eğer liste boşsa, düğüm kendine döner
    if (*head_ref == NULL) {
        *head_ref = newNode;
        newNode->next = *head_ref; // Kendine işaret etsin
        return;
    }

    // Son düğümü bul (Next'i head olan düğüm)
    while (temp->next != *head_ref) {
        temp = temp->next;
}



    // Bağlantıları güncelle
    temp->next = newNode;      // Eski son, yeni düğüme bağlandı
    newNode->next = *head_ref; // Yeni son, başa bağlandı
}

// 2. ARAYA EKLEME (Belirli bir değerden sonrasına ekleme)
void insertAfter(struct Node* head, int searchVal, int newData) {
    if (head == NULL) return;

    struct Node* temp = head;
    struct Node* newNode;

    // Aranan değeri bulmak için dön
    do {
        if (temp->data == searchVal) {
            // Değer bulundu, ekleme yap
            newNode = createNode(newData);
            
            // Araya sıkıştırma mantığı:
            newNode->next = temp->next; // Yeni -> Sonraki
            temp->next = newNode;       // Şu anki -> Yeni
            
            printf("%d degeri %d degerinden sonraya eklendi.\n", newData, searchVal);
            return;
        }
        temp = temp->next;
    } while (temp != head);

    printf("%d degeri listede bulunamadi, ekleme yapilmadi.\n", searchVal);
}

// 3. SİLME (Değere göre silme)
void deleteNode(struct Node** head_ref, int key) {
    if (*head_ref == NULL) return;

    struct Node *curr = *head_ref, *prev = NULL;

    // DURUM 1: Liste tek elemanlıysa ve o da silinecek elemansa
    if (curr->data == key && curr->next == curr) {
        *head_ref = NULL;
        free(curr);
        return;
    }

    // DURUM 2: Baş düğüm (Head) silinecekse
    // Çembersel olduğu için son düğümü bulup onun next'ini güncellemeliyiz.
    if (curr->data == key) {
        struct Node* last = *head_ref;
        
        // Son düğümü bul
        while (last->next != *head_ref) {
            last = last->next;
        }

        // Head'i bir ileri kaydır
        *head_ref = curr->next;
        
        // Son düğümü yeni head'e bağla
        last->next = *head_ref;
        
        free(curr);
        return;
    }


    // DURUM 3: Aradan veya sondan silme
    // Head olmayan bir düğümü arıyoruz
    while (curr->next != *head_ref && curr->data != key) {
        prev = curr;
        curr = curr->next;
    }

    // Eğer düğüm bulunduysa
    if (curr->data == key) {
        prev->next = curr->next;
        free(curr);
    } else {
        printf("%d listede bulunamadi.\n", key);
    }
}

int main() {
    struct Node* head = NULL;

    // Listeyi oluştur: 10 -> 20 -> 30 -> (10)
    append(&head, 10);
    append(&head, 20);
    append(&head, 30);
    
    printf("Baslangic Durumu:\n");
    printList(head);

    // Araya Ekleme: 20'den sonra 25 ekle
    insertAfter(head, 20, 25);
    printList(head);

    // Silme: 10 (Head) siliniyor
    // Head silinince son eleman (30) yeni head (20) ye bağlanmalı.
    printf("\n10 (Head) siliniyor...\n");
    deleteNode(&head, 10);
    printList(head);

    // Silme: 25 (Aradaki) siliniyor
    printf("\n25 siliniyor...\n");
    deleteNode(&head, 25);
    printList(head);

    return 0;
}