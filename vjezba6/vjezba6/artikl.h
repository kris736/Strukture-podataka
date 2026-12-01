#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct artikl* artiklPozicija;
typedef struct artikl {
	char naz[100];
	int broj;
	double cijena;
	artiklPozicija next;
}artikl;

artiklPozicija dodajArtikl(artiklPozicija head, char* naziv, int broj, double cijena);
int freeArtikl(artiklPozicija head);