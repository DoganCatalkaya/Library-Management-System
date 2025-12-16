#ifndef HEADER_H  
#define HEADER_H

#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<string.h>
#include <ctype.h>


struct Node {
    int key;            // Kitap ID'si
    char title[100];    // Kitap İsmi
    char author[100];   // Yazar
    char genre[50];     // Tür
    struct Node *left;
    struct Node *right;
    int height;
};


#endif
