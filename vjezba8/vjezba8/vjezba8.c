#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef struct tree* Position;
typedef struct tree {
    int value;
    Position treePosRight;
    Position treePosLeft;
} tree;


typedef struct red* redPozicija;
typedef struct red {
    Position element;
    redPozicija next;
} red;


Position insertTree(Position root, int value) {

    if (root == NULL) {
        root = (Position)malloc(sizeof(tree));

        if (root == NULL) {
            printf("greska pri alokaciji memorije kod umetanja novog elementa\n");
            return NULL;
        }

        root->value = value;
        root->treePosLeft = NULL;
        root->treePosRight = NULL;

        return root;
    }
    if (root->value > value) {
        root->treePosLeft = insertTree(root->treePosLeft, value);
    }
    else if (root->value < value) {
        root->treePosRight = insertTree(root->treePosRight, value);
    }
    else {
        printf("taj element vec postoji u stablu!\n");
    }

    return root;
}


Position findMin(Position root) {

    if (root == NULL) {
        return NULL;
    }

    if (root->treePosLeft == NULL) {
        return root;
    }

    else {
        return findMin(root->treePosLeft);
    }
}


Position findElementTree(Position root, int value) {

    if (root == NULL) {
        return NULL;
    }

    if (root->value == value) {
        return root;
    }

    if (root->value > value) {
        return findElementTree(root->treePosLeft, value);
    }

    else {
        return findElementTree(root->treePosRight, value);
    }
}


Position deleteElementTree(Position root, int value) {

    Position pom = NULL;

    if (root == NULL) {
        return NULL;
    }

    if (root->value > value) {
        root->treePosLeft =deleteElementTree(root->treePosLeft, value);
    }

    else if (root->value < value) {
        root->treePosRight =deleteElementTree(root->treePosRight, value);
    }

    else {

        if (root->treePosLeft == NULL && root->treePosRight == NULL) {
            free(root);
            return NULL;
        }

        else if (root->treePosLeft == NULL) {
            pom = root->treePosRight;
            free(root);

            return pom;
        }
        else if (root->treePosRight == NULL) {
            pom = root->treePosLeft;
            free(root);

            return pom;
        }
        else {
            pom = findMin(root->treePosRight);
            root->value = pom->value;
            root->treePosRight =deleteElementTree(root->treePosRight, pom->value);
        }
    }
    return root;
}


int printInorder(Position root) {

    if (root == NULL) {
        return 0;
    }
    printInorder(root->treePosLeft);
    printf("%d ", root->value);
    printInorder(root->treePosRight);

    return 0;
}


int printPreorder(Position root) {

    if (root == NULL) {
        return 0;
    }
    printf("%d ", root->value);
    printPreorder(root->treePosLeft);
    printPreorder(root->treePosRight);

    return 0;
}


int printPostorder(Position root) {

    if (root == NULL) {
        return 0;
    }
    printPostorder(root->treePosLeft);
    printPostorder(root->treePosRight);
    printf("%d ", root->value);

    return 0;
}


int dodajURed(redPozicija* pocetak, redPozicija* kraj, Position element) {

    redPozicija new = (redPozicija)malloc(sizeof(red));

    if (new == NULL) {
        printf("greska pri alokaciji memorije kod dodavanja novog elementa!\n");
        return -1;
    }

    new->element = element;
    new->next = NULL;

    if (*kraj == NULL) {
        *pocetak = new;
        *kraj = new;
    }
    else {
        (*kraj)->next = new;
        *kraj = new;
    }

    return 0;
}


Position ukloniIzReda(redPozicija* pocetak, redPozicija* kraj) {

    redPozicija pom = NULL;
    Position element = NULL;

    if (*pocetak == NULL) {
        return NULL;
    }

    pom = *pocetak;
    element = pom->element;
    *pocetak = (*pocetak)->next;

    if (*pocetak == NULL)
        *kraj = NULL;

    free(pom);

    return element;
}


int levelOrder(Position root) {

    redPozicija pocetak = NULL;
    redPozicija kraj = NULL;
    Position curr = NULL;

    if (root == NULL) {
        return 0;
    }

    if (dodajURed(&pocetak, &kraj, root) == -1)
        return -1;

    while (pocetak != NULL) {
        curr = ukloniIzReda(&pocetak, &kraj);
        printf("%d ", curr->value);

        if (curr->treePosLeft != NULL) {
            if (dodajURed(&pocetak, &kraj, curr->treePosLeft) == -1)
                return -1;
        }

        if (curr->treePosRight != NULL) {
            if (dodajURed(&pocetak, &kraj, curr->treePosRight) == -1)
                return -1;
        }
    }
    return 0;
}


int freeTree(Position root) {

    if (root == NULL) {
        return 0;
    }

    freeTree(root->treePosLeft);
    freeTree(root->treePosRight);
    free(root);

    return 0;
}


int main() {

    Position root = NULL;
    int izbor = 0;
    int value = 0;

    do {
        printf("\n------ BINARNO STABLO PRETRAZIVANJA ------\n");
        printf("1. unos novog elementa\n");
        printf("2. inorder ispis\n");
        printf("3. preorder ispis\n");
        printf("4. postorder ispis\n");
        printf("5. ispis po razinama\n");
        printf("6. pronadi element\n");
        printf("7. obrisi element\n");
        printf("0. izlaz\n");

        printf("odaberite: ");
        scanf("%d", &izbor);

        switch (izbor) {

        case 1:
            printf("unesite vrijednost: ");
            scanf("%d", &value);

            root = insertTree(root, value);
            break;

        case 2:
            printf("inorder: ");
            printInorder(root);
            printf("\n");
            break;

        case 3:
            printf("preorder: ");
            printPreorder(root);
            printf("\n");
            break;

        case 4:
            printf("postorder: ");
            printPostorder(root);
            printf("\n");
            break;

        case 5:
            printf("ispis po razinama: ");
            levelOrder(root);
            printf("\n");
            break;

        case 6:
            printf("unesite vrijednost koju trazite: ");
            scanf("%d", &value);

            if (findElementTree(root, value) != NULL) {
                printf("element je pronaden!\n");
            }
            else {
                printf("element nije pronaden!\n");
            }
            break;

        case 7:
            printf("unesite vrijednost koju zelite obrisati: ");
            scanf("%d", &value);

            if (findElementTree(root, value) != NULL) {
                root = deleteElementTree(root, value);
                printf("element je obrisan!\n");
            }
            else {
                printf("broj nije pronaden!\n");
            }
            break;


        case 0:
            printf("kraj programa!\n");
            break;

         default:
            printf("neispravan odabir!\n");
            break;
        }

    } while (izbor != 0);

    freeTree(root);

    return 0;
}