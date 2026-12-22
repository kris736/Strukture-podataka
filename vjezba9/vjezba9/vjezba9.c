#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct tree* treePos;
typedef struct tree {
    int value;
    treePos left;
    treePos right;
} tree;

treePos insert(treePos root, int value) {

    if (root == NULL) {
        root = (treePos)malloc(sizeof(tree));

        if (root == NULL) {
            printf("greska pri alokaciji memorije kod inserta!\n");
            return NULL;
        }

        root->value = value;
        root->left = NULL;
        root->right = NULL;

        return root;
    }

    if (value >= root->value) {
        root->left = insert(root->left, value);
    }
    else {
        root->right = insert(root->right, value);
    }

    return root;
}

int replace(treePos root) {

    if (root == NULL)
        return 0;

    int prevVal = root->value;

    root->value = replace(root->left) + replace(root->right);

    return root->value + prevVal;
}

int inorder(treePos root) {

    if (root == NULL)
        return 0;

    inorder(root->left);

    printf("%d ", root->value);

    inorder(root->right);

    return 0;
}

int inorderUpisDatoteka(treePos root, FILE* dat) {

    if (root == NULL)
        return 0;

    inorderUpisDatoteka(root->left, dat);

    fprintf(dat, "%d ", root->value);

    inorderUpisDatoteka(root->right, dat);

    return 0;
}

int freeTree(treePos root) {

    if (root == NULL)
        return 0;

    freeTree(root->left);
    freeTree(root->right);
    free(root);

    return 0;
}


int main() {
    treePos root = NULL;
    int broj;
    int i;

    int niz[10] = { 2, 5, 7, 8, 11, 1, 4, 2, 3, 7 };

    for (i = 0; i < 10; i++) {
        root = insert(root, niz[i]);
    }

    printf("stablo nakon umetanja:\n");
    inorder(root);

    /* b) */
    replace(root);
    printf("\n\nstablo nakon funkcije replace:\n");
    inorder(root);

    freeTree(root);
    root = NULL;


    /* c) */

    srand(time(NULL));

    for (i = 0; i < 10; i++) {
        broj = rand() % 81 + 10;
        root = insert(root, broj);
    }

    printf("\n\nstablo sa random brojevima:\n");
    inorder(root);

    FILE* fp = fopen("brojevi.txt", "w");
    if (fp == NULL) {
        printf("\ngreska pri otvaranju datoteke!\n");
        freeTree(root);
        return -1;
    }

    inorderUpisDatoteka(root, fp);
    fclose(fp);

    replace(root);

    printf("\n\nstablo nakon replace:\n");
    inorder(root);

    fp = fopen("brojevi.txt", "a");
    if (fp == NULL) {
        printf("\ngreska pri otvaranju datoteke!\n");
        freeTree(root);
        return -1;
    }

    fprintf(fp, "\n");

    inorderUpisDatoteka(root, fp);

    fclose(fp);
    freeTree(root);

    return 0;
}