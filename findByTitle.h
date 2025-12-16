#ifndef FINDBYTITLE_H
#define FINDBYTITLE_H

#include "header.h"
#include "avl.h"
#include "loadCSV.h"


// Stringi küçük harfe çevirir
void toLowerCase(char *dest, const char *src) {
    while (*src) {
        *dest = tolower((unsigned char)*src);
        dest++;
        src++;
    }
    *dest = '\0'; // String sonu
}

// Ağacı dolaşıp aranan kelimeyi içerenleri ekrana basan fonksiyon (Recursive)
void searchAndPrintMatches(struct Node* root, char* searchKey, int* foundCount) {
    if (root == NULL) return;

    // Önce sol tarafa bak
    searchAndPrintMatches(root->left, searchKey, foundCount);

    //  KONTROL 
    char titleLower[100];
    char searchLower[100];

    // Karşılaştırma için ikisini de küçük harfe çevirir
    toLowerCase(titleLower, root->title);
    toLowerCase(searchLower, searchKey);

    // strstr: titleLower içinde searchLower var mı? (Varsa pointer döner, yoksa NULL)
    if (strstr(titleLower, searchLower) != NULL) {
        printf("%-5d %-30s %-20s %-15s\n", 
               root->key, root->title, root->author, root->genre);
        (*foundCount)++;
    }

    // Sonra sağ tarafa bak
    searchAndPrintMatches(root->right, searchKey, foundCount);
}


struct Node* findByTitle(struct Node* root) {
    char searchInput[100];
    int foundCount = 0;

    printf("\n--- ISME GORE ARAMA ---\n");
    printf("Aranacak kelimeyi girin : ");
    
    int c;
    
    fgets(searchInput, 100, stdin);

    searchInput[strcspn(searchInput, "\n")] = 0;

    // Eğer boş girildiyse (önceki menüden enter kaldıysa) tekrar iste
    if (strlen(searchInput) == 0) {
        fgets(searchInput, 100, stdin);
        searchInput[strcspn(searchInput, "\n")] = 0;
    }

    printf("\n%-5s %-30s %-20s %-15s\n", "ID", "KITAP ISMI", "YAZAR", "TUR");
    printf("--------------------------------------------------------------------------\n");

    // Aramayı başlat
    searchAndPrintMatches(root, searchInput, &foundCount);

    printf("--------------------------------------------------------------------------\n");

    if (foundCount == 0) {
        printf(">> '%s' iceren bir kitap bulunamadi.\n", searchInput);
    } else {
        printf(">> Toplam %d kitap bulundu.\n", foundCount);
        
        // SİLME SEÇENEĞİ
        int idToDelete;
        printf("\nSilmek istediginiz kitabin ID'sini girin (Iptal icin 0): ");
        if (scanf("%d", &idToDelete) == 1) {
            if (idToDelete != 0) {
                
                struct Node* temp = deleteNode(root, idToDelete);
                if (temp != root) { // Eğer kök değiştiyse veya silme olduysa
                    root = temp;
                    saveTreeToCSV(root);
                    printf(">> %d ID'li kitap silindi ve dosya guncellendi.\n", idToDelete);
                } else {
                   
                    saveTreeToCSV(root); 
                    printf(">> Islem tamamlandi.\n");
                }
            }
        } else {
            // Harf girerse döngüye girmesin
            while(getchar() != '\n');
        }
    }

    return root;
}

#endif