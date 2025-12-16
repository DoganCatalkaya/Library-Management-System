#ifndef SORTBYID_H
#define SORTBYID_H

#include "header.h"


// Ağaçtaki düğüm sayısını sayar
int countNodesForId(struct Node* root) {
    if (root == NULL) return 0;
    return 1 + countNodesForId(root->left) + countNodesForId(root->right);
}

// Ağacı diziye aktarır
void storeNodesForId(struct Node* root, struct Node* arr[], int *index) {
    if (root == NULL) return;
    storeNodesForId(root->left, arr, index);
    arr[*index] = root;
    (*index)++;
    storeNodesForId(root->right, arr, index);
}

// İki düğümün yerini değiştirir 
void swapNodes(struct Node** a, struct Node** b) {
    struct Node* t = *a;
    *a = *b;
    *b = t;
}

// QUICKSORT ALGORITMASI 

// Parçalama işlemi
int partition(struct Node* arr[], int low, int high) {
    int pivot = arr[high]->key; // Pivot olarak son elemanı seçiyoruz
    int i = (low - 1); 

    for (int j = low; j <= high - 1; j++) {
        // Eğer mevcut eleman pivot'tan küçükse
        if (arr[j]->key < pivot) {
            i++;
            swapNodes(&arr[i], &arr[j]);
        }
    }
    swapNodes(&arr[i + 1], &arr[high]);
    return (i + 1);
}

// Ana QuickSort fonksiyonu
void quickSort(struct Node* arr[], int low, int high) {
    if (low < high) {
        // pi: Parçalama indeksi
        int pi = partition(arr, low, high);

        // Pivotun solu ve sağı için recursive çağrı
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}


void sortById(struct Node* root) {
    if (root == NULL) {
        printf("Listelenecek kitap yok.\n");
        return;
    }

    // Düğüm sayısını bul ve yer ayır
    int n = countNodesForId(root);
    struct Node** arr = (struct Node**)malloc(n * sizeof(struct Node*));
    if (arr == NULL) {
        printf("Hafiza hatasi!\n");
        return;
    }

    //  Ağacı diziye aktar
    int index = 0;
    storeNodesForId(root, arr, &index);

    // QuickSort ile sırala
    quickSort(arr, 0, n - 1);

    // 4. Yazdır
    printf("\n--- ID'YE GORE SIRALI LISTE (QUICKSORT) ---\n");
    printf("%-5s %-30s %-20s %-15s\n", "ID", "KITAP ISMI", "YAZAR", "TUR");
    printf("--------------------------------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%-5d %-30s %-20s %-15s\n", 
               arr[i]->key, arr[i]->title, arr[i]->author, arr[i]->genre);
    }
    printf("--------------------------------------------------------------------------\n");

    free(arr);
}

#endif