#ifndef AVL_H
#define AVL_H

#include "header.h" 


int height(struct Node *N) {
    if (N == NULL)
        return 0;
    return N->height;
}

int max(int a, int b) {
    return (a > b) ? a : b;
}


struct Node* newNode(int key, char* title, char* author, char* genre) {
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));
    if (node == NULL) {
        printf("Hafiza hatasi!\n");
        return NULL;
    }
    node->key = key;
    
    // Eğer gelen veri NULL ise boş string kopyalar, değilse veriyi kopyalar
    if (title != NULL) strcpy(node->title, title);
    else strcpy(node->title, "");

    if (author != NULL) strcpy(node->author, author);
    else strcpy(node->author, "");

    if (genre != NULL) strcpy(node->genre, genre);
    else strcpy(node->genre, "");

    node->left = NULL;
    node->right = NULL;
    node->height = 1; 
    return(node);
}

// Rotation İşlemleri

struct Node *rightRotate(struct Node *y) {
    struct Node *x = y->left;
    struct Node *T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;

    return x;
}

struct Node *leftRotate(struct Node *x) {
    struct Node *y = x->right;
    struct Node *T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;

    return y;
}

int getBalance(struct Node *N) {
    if (N == NULL)
        return 0;
    return height(N->left) - height(N->right);
}


struct Node* insert(struct Node* node, int key, char* title, char* author, char* genre) {
    //  BST Ekleme
    if (node == NULL)
        return(newNode(key, title, author, genre));

    if (key < node->key)
        node->left = insert(node->left, key, title, author, genre);
    else if (key > node->key)
        node->right = insert(node->right, key, title, author, genre);
    else 
        return node; // Eşit keylere izin yok 

    // Yükseklik Güncelleme
    node->height = 1 + max(height(node->left), height(node->right));

    // Denge Kontrolü
    int balance = getBalance(node);

    //  Dengesizlik Durumları
    
    // Sol Sol
    if (balance > 1 && key < node->left->key)
        return rightRotate(node);

    // Sağ Sağ
    if (balance < -1 && key > node->right->key)
        return leftRotate(node);

    // Sol Sağ
    if (balance > 1 && key > node->left->key) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // Sağ Sol
    if (balance < -1 && key < node->right->key) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}


// Sağ alt ağaçtaki en küçük düğümü bulan fonksiyon (Silme işlemi için gerekli)
struct Node *minValueNode(struct Node* node) {
    struct Node* current = node;
    while (current->left != NULL)
        current = current->left;
    return current;
}

// Düğüm silme fonksiyonu
struct Node* deleteNode(struct Node* root, int key) {
    // Standart BST Silme
    if (root == NULL)
        return root;

    if (key < root->key)
        root->left = deleteNode(root->left, key);
    else if (key > root->key)
        root->right = deleteNode(root->right, key);
    else {
        // Tek çocuklu veya çocuksuz düğüm
        if ((root->left == NULL) || (root->right == NULL)) {
            struct Node *temp = root->left ? root->left : root->right;

            if (temp == NULL) { // Çocuksuz
                temp = root;
                root = NULL;
            } else // Tek çocuklu
                *root = *temp; 
            
            free(temp);
        } else {
            // İki çocuklu düğüm: Sağdakilerin en küçüğünü al
            struct Node* temp = minValueNode(root->right);

            // Verileri kopyala
            root->key = temp->key;
            strcpy(root->title, temp->title);
            strcpy(root->author, temp->author);
            strcpy(root->genre, temp->genre);

            
            root->right = deleteNode(root->right, temp->key);
        }
    }

    if (root == NULL)
        return root;

    // Yüksekliği Güncelle
    root->height = 1 + max(height(root->left), height(root->right));

    //  Denge Kontrolü
    int balance = getBalance(root);

    // Dengesizlik Durumları
    // Sol Sol
    if (balance > 1 && getBalance(root->left) >= 0)
        return rightRotate(root);

    // Sol Sağ
    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // Sağ Sağ
    if (balance < -1 && getBalance(root->right) <= 0)
        return leftRotate(root);

    // Sağ Sol
    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

#endif