#ifndef SORTBYTITLE_H
#define SORTBYTITLE_H


#include <ctype.h> 
#include "header.h"


// Ağaçtaki düğüm sayısını sayar
int countNodesForTitle(struct Node* root) {
    if (root == NULL) return 0;
    return 1 + countNodesForTitle(root->left) + countNodesForTitle(root->right);
}

// Ağacı diziye aktarır
void storeNodesForTitle(struct Node* root, struct Node* arr[], int *index) {
    if (root == NULL) return;
    storeNodesForTitle(root->left, arr, index);
    arr[*index] = root;
    (*index)++;
    storeNodesForTitle(root->right, arr, index);
}

// İki stringi büyük/küçük harf duyarsız karşılaştıran fonksiyon
// s1 < s2 ise negatif, s1 > s2 ise pozitif, eşitse 0 döner
int compareCaseInsensitive(char *s1, char *s2) {
    while (*s1 && *s2) {
        char c1 = tolower((unsigned char)*s1);
        char c2 = tolower((unsigned char)*s2);
        if (c1 != c2) {
            return c1 - c2;
        }
        s1++;
        s2++;
    }
    return tolower((unsigned char)*s1) - tolower((unsigned char)*s2);
}

//  MERGESORT ALGORITMASI 

// İki alt diziyi birleştirir (Merge)
void merge(struct Node* arr[], int l, int m, int r) {
    int i, j, k;
    int n1 = m - l + 1;
    int n2 = r - m;

    // Geçici diziler oluştur
    struct Node** L = (struct Node**)malloc(n1 * sizeof(struct Node*));
    struct Node** R = (struct Node**)malloc(n2 * sizeof(struct Node*));

    if (L == NULL || R == NULL) {
        printf("Hafiza hatasi (Merge)!\n");
        return;
    }

    // Verileri geçici dizilere kopyala
    for (i = 0; i < n1; i++)
        L[i] = arr[l + i];
    for (j = 0; j < n2; j++)
        R[j] = arr[m + 1 + j];

    // Dizileri birleştir
    i = 0; 
    j = 0; 
    k = l; 
    while (i < n1 && j < n2) {
        // compareCaseInsensitive kullanarak karşılaştırma
        if (compareCaseInsensitive(L[i]->title, R[j]->title) <= 0) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    // L'de kalan elemanları kopyala
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }

    // R'de kalan elemanları kopyala
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }

    free(L);
    free(R);
}

// Ana MergeSort fonksiyonu
void mergeSort(struct Node* arr[], int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2; 

        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        
        merge(arr, l, m, r);
    }
}


void sortByTitle(struct Node* root) {
    if (root == NULL) {
        printf("Listelenecek kitap yok.\n");
        return;
    }

    //  Yer ayır
    int n = countNodesForTitle(root);
    struct Node** arr = (struct Node**)malloc(n * sizeof(struct Node*));
    if (arr == NULL) {
        printf("Hafiza hatasi!\n");
        return;
    }

    //  Ağacı diziye doldur
    int index = 0;
    storeNodesForTitle(root, arr, &index);

    //  MergeSort ile sırala
    mergeSort(arr, 0, n - 1);

    //  Yazdır
    printf("\n--- ISME GORE SIRALI LISTE (MERGESORT) ---\n");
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