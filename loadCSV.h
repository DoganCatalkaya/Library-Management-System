#ifndef LOADCSV_H
#define LOADCSV_H

#include "avl.h" 

#define MAX 256 

struct Node* loadCSV(struct Node* root) { 
    FILE* fptr;
    fptr = fopen("books.csv", "r");

    if (fptr == NULL) {
        perror("Dosya acilamadi");
        return root; // Hata olursa mevcut ağacı bozmadan geri döndür
    }

    char line[MAX];

    // Headerı  atla
    fgets(line, sizeof(line), fptr);

    while (fgets(line, sizeof(line), fptr)) {
        
        
        char* idStr = strtok(line, ",");
        char* kitapIsmi = strtok(NULL, ",");
        char* yazar = strtok(NULL, ",");
        char* tur = strtok(NULL, "\n"); 

        // Eğer satırda eksik veri varsa atla
        if (idStr == NULL || kitapIsmi == NULL || yazar == NULL || tur == NULL) {
            continue;
        }

        // ID'yi stringden integer'a çevirir
        int id = atoi(idStr);

        // AVL Ağacına ekle
        root = insert(root, id, kitapIsmi, yazar, tur);
    }

    fclose(fptr);
    printf("CSV dosyasi basariyla yuklendi ve agaca eklendi.\n");
    
    return root; 
}

// DOSYA GUNCELLEME

// Ağacı dolaşıp dosyaya yazan yardımcı fonksiyon (Pre-Order)
void writeNodeToFile(struct Node* root, FILE* fptr) {
    if (root != NULL) {
        fprintf(fptr, "%d,%s,%s,%s\n", root->key, root->title, root->author, root->genre);
        writeNodeToFile(root->left, fptr);
        writeNodeToFile(root->right, fptr);
    }
}

// Tüm ağacı CSV dosyasına kaydeden fonksiyon
void saveTreeToCSV(struct Node* root) {
    FILE *fptr = fopen("books.csv", "w"); // "w" modu dosyayı sıfırlar
    if (fptr == NULL) {
        printf("Hata: Dosya guncellenemedi!\n");
        return;
    }

    // Header ekler
    fprintf(fptr, "ID,Kitap Ismi,Yazar,Tur\n");

    // Ağaçtaki verileri yazar
    writeNodeToFile(root, fptr);

    fclose(fptr);
    printf(">> Dosya guncellendi.\n");
}

#endif