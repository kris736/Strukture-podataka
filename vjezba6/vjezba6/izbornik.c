#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#include "izbornik.h"

racunPozicija ucitajSveRacune() {
    racunPozicija lista = NULL;
    char imeDat[100];

    FILE* dat = fopen("racuni.txt", "r");

    if (dat == NULL) {
        printf("greska kod ucitavanja datoteke u mainu!\n");
        return NULL;
    }

    while (fscanf(dat, "%99s", imeDat) == 1) {
        lista = ucitavanjeRacuna(lista, imeDat);
    }

    fclose(dat);

    return lista;
}

int izbornik(racunPozicija lista) {
    char naziv[100];
    char odDatuma[11];
    char doDatuma[11];
    char datum[11];
    int izbor;

    do {
        printf("\n========== IZBORNIK ==========\n");
        printf("1. pretrazi artikl u razdoblju\n");
        printf("2. ispisi sve racune\n");
        printf("3. ukupna potrosnja\n");
        printf("4. najskuplji artikl\n");
        printf("5. najjeftiniji artikl\n");
        printf("6. najcesce kupovani artikl\n");
        printf("7. najrjede kupovani artikl\n");
        printf("8. ispisi racune za odredeni datum\n");
        printf("9. pronadi najskuplji racun\n");
        printf("10. pronadi najjeftiniji racun\n");
        printf("0. izlaz\n");
        printf("==============================\n");

        printf("odaberite opciju: ");
        scanf("%d", &izbor);

        switch (izbor) {
        case 1:
            printf("unesite naziv artikla: ");
            scanf(" %99s", naziv);

            printf("unesite pocetni datum: ");
            scanf("%10s", odDatuma);

            printf("unesite zavrsni datum: ");
            scanf("%10s", doDatuma);

            pretraziArtiklRazdoblje(lista, naziv, odDatuma, doDatuma);
            break;

        case 2:
            ispisiSveRacune(lista);
            break;

        case 3:
            ukupnaPotrosnja(lista);
            break;

        case 4:
            najskupljiArtikl(lista);
            break;

        case 5:
            najjeftinijiArtikl(lista);
            break;
        
        case 6:
            najcesceKupljeniArtikl(lista);
            break;

        case 7:
            najrjedeKupljeniArtikl(lista);
            break;

        case 8:
            printf("unesite datum: ");
            scanf("%10s", datum);

            ispisiRacuneDatum(lista, datum);
            break;

        case 9:
            nadiNajskupljiRacun(lista);
            break;

        case 10:
            nadiNajjeftinijiRacun(lista);
            break;

        case 0:
            printf("izlaz iz programa!\n");
            break;

        default:
            printf("nepostojeca opcija!\n");
        }

    } while (izbor != 0);

    return 0;
}