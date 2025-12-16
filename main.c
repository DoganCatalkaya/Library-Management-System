#include "header.h"
#include "avl.h"
#include "loadCSV.h"
#include "menu.h"
#include "addBook.h"
#include "sortById.h"
#include "sortByTitle.h"
#include "findById.h"
#include "findByTitle.h"
#include "recommendation.h" 

int main() {
    struct Node* root = NULL;
    int secim;

    // Program açıldığında verileri CSV'den yükler 
    root = loadCSV(root);

    do {
        printMenu();
        // Menü seçimini al
        if (scanf("%d", &secim) != 1) { 
            // Eğer kullanıcı harf girerse sonsuz döngüye girmesin diye koruma
            while (getchar() != '\n'); 
            secim = -1; // Geçersiz seçim yapılmış gibi davran
        }

        switch (secim) {
            case 1:
                // Kitap ekle (AVL)
                root = addBook(root);
                break;
            case 2:
                // ID ile Ara ve Sil (AVL)
                root = findById(root);
                break;
            case 3:
                // İsim ile Ara ve Sil (AVL)
                root = findByTitle(root);
                break;
            case 4:
                // ID'ye Göre Sırala (QuickSort)
                sortById(root);
                break;
            case 5:
                // İsme Göre Sırala (MergeSort)
                sortByTitle(root);
                break;
            case 6:
                // Benzer Kitaplar (BFS & Queue)
                getRecommendations(root);
                break;
            case 7:
                printf("Cikis yapiliyor... Iyi gunler!\n");
                break;
            default:
                printf("Gecersiz secim! Lutfen tekrar deneyin.\n");
        }
    } while (secim != 7);

    return 0;
}