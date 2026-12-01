#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#include "izbornik.h"

int main() {
    racunPozicija lista = NULL;

    lista = ucitajSveRacune();

    izbornik(lista);

    oslobodiRacune(lista);

    return 0;
}
