#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "artikl.h"

typedef struct racun* racunPozicija;
typedef struct racun {
	char datum[11];
	artiklPozicija artikli;
	racunPozicija next;
}racun;

racunPozicija dodajRacun(racunPozicija head, char* datum);
racunPozicija ucitavanjeRacuna(racunPozicija head, char* imeDat);
int provjeriDatum(char* datum);
int pretraziArtiklRazdoblje(racunPozicija head, char* naziv, char* odDatuma, char* doDatuma);
int ispisiSveRacune(racunPozicija head);
int ukupnaPotrosnja(racunPozicija head);
int najskupljiArtikl(racunPozicija head);
int najjeftinijiArtikl(racunPozicija head);
int najcesceKupljeniArtikl(racunPozicija lista);
int najrjedeKupljeniArtikl(racunPozicija lista);
int ispisiRacuneDatum(racunPozicija head, char* datum);
int nadiNajskupljiRacun(racunPozicija head);
int nadiNajjeftinijiRacun(racunPozicija head);

int oslobodiRacune(racunPozicija head);
