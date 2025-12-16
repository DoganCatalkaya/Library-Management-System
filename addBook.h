#ifndef ADDBOOK_H
#define ADDBOOK_H

#include "header.h"
#include "avl.h" 

// Satır sonu temizleme
void temizle(char *str) {
    str[strcspn(str, "\n")] = 0;
}

// Verilen ID ağaçta var mı diye bakar
int idVarMi(struct Node* root, int id) {
    if (root == NULL) 
        return 0; // Yok
    
    if (root->key == id) 
        return 1; // Var
    
    if (root->key < id) 
        return idVarMi(root->right, id);
    
    return idVarMi(root->left, id);
}

// 1'den başlar, ağaçta olmayan ilk sayıyı döndürür
int getFirstAvailableId(struct Node* root) {
    int id = 1;
    // id ağaçta olduğu sürece bir arttır
    while (idVarMi(root, id)) {
        id++;
    }
    return id;
}

struct Node* addBook(struct Node* root) {
    char title[100];
    char author[100];
    char genre[50];
    int id;

    printf("\n--- YENI KITAP EKLE ---\n");

    // OTOMATİK ID BELİRLEME
    id = getFirstAvailableId(root);
    printf(">> Otomatik atanan ID: %d\n", id);

    //  İsim Alır
    printf("Kitap Ismi: ");
    int c;
    while ((c = getchar()) != '\n' && c != EOF); // Buffer temizle 
    fgets(title, 100, stdin);
    temizle(title); 

    // Yazar Alır
    printf("Yazar: ");
    fgets(author, 100, stdin);
    temizle(author);

    // Tür Alır
    printf("Tur: ");
    fgets(genre, 50, stdin);
    temizle(genre);

    // Ağaca Ekle 
    root = insert(root, id, title, author, genre);
    printf("\n>> Kitap hafizaya (Agaca) eklendi.\n");

    //  CSV Dosyasına Ekle 
    FILE *fptr = fopen("books.csv", "a"); 
    if (fptr == NULL) {
        printf("Hata: Dosyaya yazilamadi!\n");
        return root;
    }

    fprintf(fptr, "%d,%s,%s,%s\n", id, title, author, genre);
    
    fclose(fptr);
    printf(">> Kitap 'books.csv' dosyasina kaydedildi.\n");

    return root; 
}

#endif