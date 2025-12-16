#ifndef RECOMMENDATION_H
#define RECOMMENDATION_H

#include "header.h"

//  QUEUE 

// Kuyrukta AVL ağacındaki düğümlerin adresleri tutulacak
struct QNode {
    struct Node* treeNode; 
    struct QNode* next;    
};

struct Queue {
    struct QNode *front, *rear;
};


struct Queue* createQueue() {
    struct Queue* q = (struct Queue*)malloc(sizeof(struct Queue));
    q->front = q->rear = NULL;
    return q;
}


void enqueue(struct Queue* q, struct Node* node) {
    // Yeni kuyruk
    struct QNode* temp = (struct QNode*)malloc(sizeof(struct QNode));
    temp->treeNode = node;
    temp->next = NULL;

    // Kuyruk boşsa hem baş hem son bu yeni düğümdürür
    if (q->rear == NULL) {
        q->front = q->rear = temp;
        return;
    }

    // Değilse sona ekle ve kuyruğun sonunu günceller
    q->rear->next = temp;
    q->rear = temp;
}


struct Node* dequeue(struct Queue* q) {
    if (q->front == NULL)
        return NULL;

    // Baştaki düğümü alır
    struct QNode* temp = q->front;
    struct Node* node = temp->treeNode;

    q->front = q->front->next;

    // Eğer kuyruk boşaldıysa rear'ı da NULL yap
    if (q->front == NULL)
        q->rear = NULL;

    free(temp); // Kuyruk düğümünü hafızadan siler
    return node;
}

// Kuyruk boş mu kontrolü
int isQueueEmpty(struct Queue* q) {
    return (q->front == NULL);
}

//  ID ARAMA (Recursive)
struct Node* findBookForRec(struct Node* root, int id) {
    if (root == NULL || root->key == id)
        return root;
    if (root->key < id)
        return findBookForRec(root->right, id);
    return findBookForRec(root->left, id);
}

//  BFS ILE ONERI 

void getRecommendations(struct Node* root) {
    int id;
    printf("\n--- KITAP ONERISI (BFS & Queue) ---\n");
    printf("Begendiginiz bir kitabin ID'sini girin: ");
    scanf("%d", &id);

    // referans kitabı bulur
    struct Node* targetBook = findBookForRec(root, id);

    if (targetBook == NULL) {
        printf(">> HATA: %d ID'li kitap bulunamadi.\n", id);
        return;
    }

    char* targetGenre = targetBook->genre;
    printf("\n>> Secilen Kitap: %s\n", targetBook->title);
    printf(">> Tur: %s\n", targetGenre);
    printf(">> Bu turdeki diger kitaplar araniyor (BFS ile)...\n\n");

    printf("%-5s %-30s %-20s %-15s\n", "ID", "KITAP ISMI", "YAZAR", "TUR");
    printf("--------------------------------------------------------------------------\n");

    // BFS ALGORITMASI 

    struct Queue* q = createQueue();
    if (root != NULL) {
        enqueue(q, root);
    }

    int count = 0;

    // Kuyruk boşalana kadar döner
    while (!isQueueEmpty(q)) {
        // Sıradaki elemanı çek
        struct Node* current = dequeue(q);

        //  Türü aynı mı ve kendisi değil mi kontrolü
        if (strcmp(current->genre, targetGenre) == 0 && current->key != id) {
            printf("%-5d %-30s %-20s %-15s\n", 
                   current->key, current->title, current->author, current->genre);
            count++;
        }

        // Varsa sol çocuğu kuyruğa ekle
        if (current->left != NULL)
            enqueue(q, current->left);

        // Varsa sağ çocuğu kuyruğa ekle
        if (current->right != NULL)
            enqueue(q, current->right);
    }

    if (count == 0) {
        printf("Bu turde baska kitap bulunamadi.\n");
    }

    printf("--------------------------------------------------------------------------\n");
    
    // Kuyruk yapısını temizler
    free(q);
}

#endif