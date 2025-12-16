#ifndef FINDBYID_H
#define FINDBYID_H

#include "header.h"
#include "avl.h"
#include "loadCSV.h" 

// Ağaçta düğüm arayan fonksiyon
struct Node* searchNode(struct Node* root, int id) {
    if (root == NULL || root->key == id)
        return root;
    
    if (root->key < id)
        return searchNode(root->right, id);
    
    return searchNode(root->left, id);
}

//  Hem arar hem silme sorar
struct Node* findById(struct Node* root) {
    int id;
    printf("\nAranacak Kitap ID: ");
    scanf("%d", &id);

    struct Node* found = searchNode(root, id);

    if (found != NULL) {
        printf("\n--- BULUNAN KITAP ---\n");
        printf("ID    : %d\n", found->key);
        printf("Isim  : %s\n", found->title);
        printf("Yazar : %s\n", found->author);
        printf("Tur   : %s\n", found->genre);
        printf("---------------------\n");

        // SİLME 
        char secim;
        printf("Bu kitabi silmek ister misiniz? (E/H): ");
        getchar(); // Buffer için
        scanf("%c", &secim);

        if (secim == 'e' || secim == 'E') {
            root = deleteNode(root, id); // Nodedan siler
            saveTreeToCSV(root);         // CSV'den siler
            printf(">> Kitap basariyla silindi.\n");
        } else {
            printf(">> Islem iptal edildi, kitap silinmedi.\n");
        }

    } else {
        printf("\n>> HATA: %d ID'li kitap bulunamadi.\n", id);
    }

    return root; 
}

#endif