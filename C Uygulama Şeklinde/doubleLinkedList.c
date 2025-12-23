#include <stdio.h>
#include <stdlib.h>

// Düğüm (Node) Yapısı
struct Node {
    int data;
    struct Node* next; // Sonraki düğüm
    struct Node* prev; // Önceki düğüm
};

// Yeni düğüm oluşturma fonksiyonu (Kod tekrarını önlemek için)
struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->next = NULL;
    newNode->prev = NULL;
    return newNode;
}

// 1. TRAVERSAL (Listeyi Gezme ve Yazdırma)
void printList(struct Node* head) {
    struct Node* temp = head;
    printf("Liste (Ileri): NULL <-> ");
    while (temp != NULL) {
        printf("%d <-> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

// Listenin sonuna ekleme (Listeyi oluşturmak için yardımcı fonksiyon)
void append(struct Node** head_ref, int new_data) {
    struct Node* newNode = createNode(new_data);
    struct Node* last = *head_ref;

    if (*head_ref == NULL) {
        *head_ref = newNode;
        return;
    }

    while (last->next != NULL)
        last = last->next;

    last->next = newNode;
    newNode->prev = last;
}

// 2. ARAYA EKLEME (Verilen bir düğümden sonrasına ekleme)
void insertAfter(struct Node* prev_node, int new_data) {
    // 1. Önceki düğümün varlığını kontrol et
    if (prev_node == NULL) {
        printf("Hata: Onceki dugum NULL olamaz.\n");
        return;
    }

    // 2. Yeni düğümü oluştur
    struct Node* newNode = createNode(new_data);

    // 3. Yeni düğümün next'i, prev_node'un next'i olsun
    newNode->next = prev_node->next;

    // 4. Yeni düğümün prev'i, prev_node olsun
    newNode->prev = prev_node;

    // 5. prev_node'un next'ini yeni düğüm yap
    prev_node->next = newNode;

    // 6. Eğer yeni düğüm son düğüm değilse, ondan sonrakinin prev'ini güncelle
    if (newNode->next != NULL) {
        newNode->next->prev = newNode;
    }
}

// 3. SİLME (Değere Göre Silme)
void deleteNode(struct Node** head_ref, int key) {
    struct Node* temp = *head_ref;

    // Liste boşsa
    if (*head_ref == NULL) return;

    // Silinecek düğümü ara
    while (temp != NULL && temp->data != key) {
        temp = temp->next;
    }

    // Düğüm bulunamadıysa
    if (temp == NULL) {
        printf("%d listede bulunamadi.\n", key);
        return;
    }

    // --- Bağlantıları Güncelleme ---

    // Eğer silinecek düğüm baş (head) ise
    if (*head_ref == temp) {
        *head_ref = temp->next;
    }

    // Silinecek düğümün NEXT'i boş değilse (Yani sonda değilse)
    // Bir sonrakinin 'prev' göstergesini, silinenin 'prev'ine bağla.
    if (temp->next != NULL) {
        temp->next->prev = temp->prev;
    }

    // Silinecek düğümün PREV'i boş değilse (Yani başta değilse)
    // Bir öncekinin 'next' göstergesini, silinenin 'next'ine bağla.
    if (temp->prev != NULL) {
        temp->prev->next = temp->next;
    }

    // Hafızayı temizle
    free(temp);
}




int main() {
    struct Node* head = NULL;

    // İlk listeyi oluşturalım: 10 <-> 20 <-> 30
    append(&head, 10);
    append(&head, 20);
    append(&head, 30);

    printf("Baslangic Listesi:\n");
    printList(head);

    // Araya Ekleme Testi: 10 ile 20'nin arasına değil,
    // head->next (yani 20)'den sonrasına 25 ekleyelim.
    // Durum: 10 <-> 20 <-> 25 <-> 30 olacak.
    // head->next = 20 değerindeki düğüm.
    printf("\n20'den sonraya 25 ekleniyor (Araya Ekleme)...\n");
    insertAfter(head->next, 25);
    printList(head);

    // Silme Testi: 20'yi silelim.
    // Beklenen: 10 <-> 25 <-> 30
    printf("\n20 siliniyor (Silme)...\n");
    deleteNode(&head, 20);
    printList(head);

    // Başı Silme Testi: 10'u silelim
    printf("\n10 siliniyor (Basi Silme)...\n");
    deleteNode(&head, 10);
    printList(head);

    return 0;
}