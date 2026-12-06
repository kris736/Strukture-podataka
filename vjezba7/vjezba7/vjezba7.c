#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct directory* dirPosition;
typedef struct directory {
    dirPosition next;
    dirPosition subDir;
    char name[100];
} dir;


typedef struct Stack* StackPosition;
typedef struct Stack {
    dirPosition dirLevel;
    StackPosition next;
} stack;

/*md sluzi za stvaranje novog direktorija*/
int md(dirPosition current, char* name) {
    dirPosition pom = NULL;

    if (current == NULL || name == NULL) {
        printf("greska kod md!\n");
        return -1;
    }

    pom = current->subDir;

    while (pom != NULL) {
        if (strcmp(pom->name, name) == 0) {
            printf("direktorij vec postoji!\n");
            return -1;
        }
        pom = pom->next;
    }

    dirPosition newDir = (dirPosition)malloc(sizeof(dir));

    if (newDir == NULL) {
        printf("greska pri alokaciji memorije za newDir!\n");
        return -1;
    }

    strcpy(newDir->name, name);
    newDir->next = NULL;
    newDir->subDir = NULL;

    if (current->subDir == NULL) {
        current->subDir = newDir;
    }
    else {
        pom = current->subDir;
        while (pom->next != NULL) {
            pom = pom->next;
        }
        pom->next = newDir;
    }

    return 0;
}

int push(StackPosition* top, dirPosition current) {

    StackPosition newElement = (StackPosition)malloc(sizeof(stack));

    if (newElement == NULL) {
        printf("greska pri alokaciji memorije u pushu!\n");
        return -1;
    }

    newElement->dirLevel = current;
    newElement->next = *top;
    *top = newElement;

    return 0;
}

int pop(StackPosition* top, dirPosition* current) {
    StackPosition pom = *top;

    if (pom == NULL) {
        printf("stog je prazan!\n");
        return -1;
    }

    *current = pom->dirLevel;
    *top = pom->next;

    free(pom);

    return 0;
}

/*cd sluzi za ulazak u poddirektorij koji zelimo*/
int cd(dirPosition* current, StackPosition* top, char* name) {
    dirPosition pom = NULL;

    if (*current == NULL || name == NULL) {
        printf("greska kod cd!\n");
        return -1;
    }

    pom = (*current)->subDir;

    while (pom != NULL) {
        if (strcmp(pom->name, name) == 0) {
            if (push(top, *current) == -1) {
                printf("dodavanje na stog nije uspjelo!\n");
                return -1;
            }
            *current = pom;

            return 0;
        }
        pom = pom->next;
    }
    printf("direktorij nije pronadjen!\n");

    return -1;
}

/*s ovim ispisujemo sadrzaj trenutnog direktorija*/
int ispisiDir(dirPosition current, int razina) {
    dirPosition pom = NULL;

    if (current == NULL) {
        return -1;
    }

    pom = current->subDir;

    while (pom != NULL) {
        for (int i = 0; i < razina; i++) {
            printf("    ");
        }
        printf("<DIR>    %s\n", pom->name);
        ispisiDir(pom, razina + 1);
        pom = pom->next;
    }

    return 0;
}

int freeTree(dirPosition current) {
    dirPosition pom = NULL;

    while (current != NULL) {
        pom = current->next;

        freeTree(current->subDir);

        free(current);

        current = pom;
    }

    return 0;
}

int freeStack(StackPosition top) {
    StackPosition pom = NULL;

    while (top != NULL) {
        pom = top;
        top = top->next;
        free(pom);
    }

    return 0;
}

int main() {
    dirPosition current = NULL;
    StackPosition top = NULL;

    char name[100];
    int izbor = 0;

    dirPosition root = (dirPosition)malloc(sizeof(dir));

    if (root == NULL) {
        printf("greska pri alokaciji memorije root!\n");
        return -1;
    }

    strcpy(root->name, "root");
    root->next = NULL;
    root->subDir = NULL;

    current = root;

    do {
        printf("\ntrenutni direktorij: %s", current->name);

        printf("\n\n1 - md (novi direktorij)");
        printf("\n2 - cd dir (ulazak u direktorij)");
        printf("\n3 - cd.. (povratak u prethodni direktorij)");
        printf("\n4 - dir (ispis sadrzaja trenutnog direktorija)");
        printf("\n5 - izlaz");
        printf("\n\nodaberite sto zelite od navedenoga: ");

        if (scanf("%d", &izbor) != 1) {
            printf("neispravan unos!\n");
            while (getchar() != '\n');
            continue;
        }

        switch (izbor) {
        case 1:
            printf("unesite ime direktorija: ");
            scanf("%99s", name);

            if (md(current, name) == 0)
                printf("direktorij uspjesno stvoren!\n");
            else
                printf("greska pri stvaranju direktorija!\n");
            break;

        case 2:
            printf("unesite ime direktorija: ");
            scanf("%99s", name);

            if (cd(&current, &top, name) == 0)
                printf("uspjesno ste usli u direktorij!\n");
            else
                printf("ulazak u direktorij nije uspio!\n");
            break;

        case 3:
            if (pop(&top, &current) == 0)
                printf("vratili ste se u prethodni direktorij!\n");
            else
                printf("vec ste u pocetnom direktoriju!\n");
            break;

        case 4:
            printf("sadrzaj direktorija %s:\n", current->name);
            ispisiDir(current, 0);
            break;

        case 5:
            printf("izlaz iz programa!\n");
            break;

        default:
            printf("neispravan odabir!\n");
        }

    } while (izbor != 5);

    freeStack(top);
    freeTree(root);

    return 0;
}