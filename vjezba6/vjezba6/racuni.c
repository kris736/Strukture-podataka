#include "racuni.h"

racunPozicija dodajRacun(racunPozicija head, char* datum) {
	racunPozicija new = NULL;
	racunPozicija curr = NULL;

	new = (racunPozicija)malloc(sizeof(racun));
	if (new == NULL) {
		return head;
	}

	strcpy(new->datum, datum);
	new->artikli = NULL;
	new->next = NULL;

	if (head == NULL || strcmp(datum, head->datum) < 0) {
		new->next = head;
		return new;
	}
	curr = head;
	while (curr->next != NULL && strcmp(curr->next->datum, datum) <= 0) {
		curr = curr->next;
	}

	new->next = curr->next;
	curr->next = new;

	return head;
}

racunPozicija ucitavanjeRacuna(racunPozicija head, char* imeDat) {

	FILE* dat = fopen(imeDat, "r");
	if (dat == NULL) {
		printf("greska kod ucitavanja datoteke!\n");
		return head;
	}


	char datum[11];
	char naziv[100];
	int broj;
	double cijena;

	if (fscanf(dat, "%10s", datum) != 1) {
		fclose(dat);
		return head;
	}

	head = dodajRacun(head, datum);
	racunPozicija curr = head;

	while (curr->next != NULL && strcmp(curr->next->datum, datum) <= 0) {
		curr = curr->next;
	}

	while (fscanf(dat, " %99s %d %lf", naziv, &broj, &cijena) == 3) {
		curr->artikli = dodajArtikl(curr->artikli, naziv, broj, cijena);
	}
	fclose(dat);

	return head;
}

int provjeriDatum(char* datum) {
	int godina;
	int mjesec;
	int dan;

	int daniUMjesecu[] = {31, 28, 31, 30, 31, 30,31, 31, 30, 31, 30, 31};

	if (strlen(datum) != 10 || datum[4] != '-' || datum[7] != '-') {
		return -1;
	}

	for (int i = 0; i < 10; i++) {
		if (i != 4 && i != 7) {
			if (datum[i] < '0' || datum[i] > '9') {
				return -1;
			}
		}
	}

	sscanf(datum, "%4d-%2d-%2d", &godina, &mjesec, &dan);

	if (godina < 1 || mjesec < 1 || mjesec > 12) {
		return -1;
	}
	if (dan < 1 || dan > daniUMjesecu[mjesec - 1]) {
		return -1;
	}
	return 0;
}

int pretraziArtiklRazdoblje(racunPozicija head, char* naziv, char* odDatuma, char* doDatuma) {
	racunPozicija curr = head;
	artiklPozicija a = NULL;

	int ukupnaKolicina = 0;
	double ukupnoPotroseno = 0;

	if (provjeriDatum(odDatuma) == -1 || provjeriDatum(doDatuma) == -1) {
		printf("uneseni datum nije tocan!\n");
		return -1;
	}

	if (strcmp(odDatuma, doDatuma) > 0) {
		printf("pocetni datum mora biti prije zavrsnog datuma!\n");
		return -1;
	}


	while (curr != NULL) {
		if (strcmp(curr->datum, odDatuma) >= 0 && strcmp(curr->datum, doDatuma) <= 0) {
			a = curr->artikli;

			while (a != NULL) {
				if (strcmp(a->naz, naziv) == 0) {
					ukupnaKolicina += a->broj;
					ukupnoPotroseno += a->broj * a->cijena;
				}
				a = a->next;
			}
		}
		curr = curr->next;
	}


	printf("\nREZULTAT:\n");
	printf("artikl: %s\n", naziv);
	printf("sveukupno kupljeno: %d proizvod/a\n", ukupnaKolicina);
	printf("sveukupno potroseno na taj proizvod: %.2f eura\n", ukupnoPotroseno);

	return 0;
}

int ispisiSveRacune(racunPozicija head) {
	racunPozicija curr = head;
	artiklPozicija a = NULL;

	if (head == NULL) {
		printf("nema racuna!\n");
		return -1;
	}

	while (curr != NULL) {
		printf("\nracun: %s\n", curr->datum);

		a = curr->artikli;

		while (a != NULL) {
			printf("%s - %d kom - %.2f eura\n", a->naz, a->broj, a->cijena);
			a = a->next;
		}
		curr = curr->next;
	}
	return 0;
}

int ukupnaPotrosnja(racunPozicija head) {
	racunPozicija curr = head;
	artiklPozicija a = NULL;

	double ukupno = 0;

	while (curr != NULL) {
		a = curr->artikli;

		while (a != NULL) {
			ukupno += a->broj * a->cijena;
			a = a->next;
		}
		curr = curr->next;
	}

	printf("\nukupna potrosnja je: %.2f eura\n", ukupno);

	return 0;
}

int najskupljiArtikl(racunPozicija head) {
	racunPozicija curr = head;
	artiklPozicija a = NULL;
	artiklPozicija najskupljiArtikl = NULL;

	if (head == NULL) {
		printf("nema racuna!\n");
		return -1;
	}

	while (curr != NULL) {
		a = curr->artikli;

		while (a != NULL) {
			if (najskupljiArtikl == NULL || a->cijena > najskupljiArtikl->cijena) {
				najskupljiArtikl = a;
			}
			a = a->next;
		}
		curr = curr->next;
	}

	if (najskupljiArtikl == NULL) {
		printf("nema artikala!\n");
		return -1;
	}
	printf("\nnajskuplji artikl je %s sa cijenom od %.2f eura\n", najskupljiArtikl->naz, najskupljiArtikl->cijena);

	return 0;
}

int najjeftinijiArtikl(racunPozicija head) {
	racunPozicija curr = head;
	artiklPozicija a = NULL;
	artiklPozicija najjeftinijiArtikl = NULL;

	if (head == NULL) {
		printf("nema racuna!\n");
		return -1;
	}

	while (curr != NULL) {
		a = curr->artikli;

		while (a != NULL) {
			if (najjeftinijiArtikl == NULL || a->cijena < najjeftinijiArtikl->cijena) {
				najjeftinijiArtikl = a;
			}
			a = a->next;
		}
		curr = curr->next;
	}

	if (najjeftinijiArtikl == NULL) {
		printf("nema artikala!\n");
		return -1;
	}
	printf("\nnajjeftiniji artikl je %s sa cijenom od %.2f eura\n", najjeftinijiArtikl->naz, najjeftinijiArtikl->cijena);

	return 0;
}

int najcesceKupljeniArtikl(racunPozicija lista) {
	racunPozicija curr = lista;

	artiklPozicija listaArtikala = NULL;
	artiklPozicija a = NULL;
	artiklPozicija pom= NULL;
	artiklPozicija najcesci = NULL;

	if (lista == NULL) {
		printf("nema racuna!\n");
		return -1;
	}

	while (curr != NULL) {
		a = curr->artikli;

		while (a != NULL) {
			pom = listaArtikala;

			while (pom != NULL && strcmp(pom->naz, a->naz) != 0) {
				pom = pom->next;
			}
			if (pom != NULL) {
				pom->broj += a->broj;
			}
			else {
				listaArtikala = dodajArtikl(listaArtikala, a->naz, a->broj, a->cijena);
			}
			a = a->next;
		}
		curr = curr->next;
	}
	a = listaArtikala;

	while (a != NULL) {
		if (najcesci == NULL || a->broj > najcesci->broj) {
			najcesci = a;
		}
		a = a->next;
	}

	if (najcesci == NULL) {
		printf("nema artikala!\n");
		freeArtikl(listaArtikala);
		return -1;
	}

	printf("\nnajcesce kupljeni artikl je/su %s i kupljeno je ukupno %d komad/a.\n", najcesci->naz, najcesci->broj);

	freeArtikl(listaArtikala);

	return 0;
}

int najrjedeKupljeniArtikl(racunPozicija lista) {
	racunPozicija curr = lista;

	artiklPozicija listaArtikala = NULL;
	artiklPozicija a = NULL;
	artiklPozicija pom = NULL;
	artiklPozicija najrjedi = NULL;

	if (lista == NULL) {
		printf("nema racuna!\n");
		return -1;
	}

	while (curr != NULL) {
		a = curr->artikli;

		while (a != NULL) {
			pom = listaArtikala;

			while (pom != NULL && strcmp(pom->naz, a->naz) != 0) {
				pom = pom->next;
			}
			if (pom != NULL) {
				pom->broj += a->broj;
			}
			else {
				listaArtikala = dodajArtikl(listaArtikala, a->naz, a->broj, a->cijena);
			}
			a = a->next;
		}
		curr = curr->next;
	}
	a = listaArtikala;

	while (a != NULL) {
		if (najrjedi == NULL || a->broj < najrjedi->broj) {
			najrjedi = a;
		}
		a = a->next;
	}

	if (najrjedi == NULL) {
		printf("nema artikala!\n");
		freeArtikl(listaArtikala);
		return -1;
	}

	printf("\nnajrjede kupljeni artikl je/su %s i kupljeno je ukupno %d komad/a.\n", najrjedi->naz, najrjedi->broj);

	freeArtikl(listaArtikala);

	return 0;
}

int ispisiRacuneDatum(racunPozicija head, char* datum) {
	racunPozicija curr = head;
	artiklPozicija a = NULL;
	int pronaden = 0;

	if (provjeriDatum(datum) == -1) {
		printf("uneseni datum nije ispravan!\n");
		return -1;
	}

	while (curr != NULL) {
		if (strcmp(curr->datum, datum) == 0) {
			pronaden = 1;
			printf("\nracun: %s\n", curr->datum);

			a = curr->artikli;

			while (a != NULL) {
				printf("%s %d %.2f\n", a->naz, a->broj, a->cijena);
				a = a->next;
			}
		}
		curr = curr->next;
	}

	if (pronaden == 0) {
		printf("nema racuna za uneseni datum!\n");
		return -1;
	}
	return 0;
}

int nadiNajskupljiRacun(racunPozicija head) {
	racunPozicija curr = head;
	racunPozicija najskuplji = NULL;

	artiklPozicija a = NULL;

	double ukupno = 0;
	double najvecaPotrosnja = 0;

	if (head == NULL) {
		printf("nema racuna!\n");
		return -1;
	}

	while (curr != NULL) {
		ukupno = 0;

		a = curr->artikli;

		while (a != NULL) {
			ukupno += a->broj * a->cijena;
			a = a->next;
		}

		if (najskuplji == NULL || ukupno > najvecaPotrosnja) {
			najvecaPotrosnja = ukupno;
			najskuplji = curr;
		}
		curr = curr->next;
	}

	if (najskuplji == NULL) {
		printf("nema racuna!\n");
		return -1;
	}

	printf("\nnajskuplji racun je izdan %s i njegova vrijednost je %.2f eura.\n", najskuplji->datum, najvecaPotrosnja);

	return 0;
}

int nadiNajjeftinijiRacun(racunPozicija head) {
	racunPozicija curr = head;
	racunPozicija najjeftiniji = NULL;

	artiklPozicija a = NULL;

	double ukupno = 0;
	double najmanjaPotrosnja = 0;

	if (head == NULL) {
		printf("nema racuna!\n");
		return -1;
	}

	while (curr != NULL) {
		ukupno = 0;

		a = curr->artikli;

		while (a != NULL) {
			ukupno += a->broj * a->cijena;
			a = a->next;
		}

		if (najjeftiniji == NULL || ukupno < najmanjaPotrosnja) {
			najmanjaPotrosnja = ukupno;
			najjeftiniji = curr;
		}
		curr = curr->next;
	}

	if (najjeftiniji == NULL) {
		printf("nema racuna!\n");
		return -1;
	}

	printf("\nnajjeftiniji racun je izdan %s i njegova vrijednost je %.2f eura.\n", najjeftiniji->datum, najmanjaPotrosnja);

	return 0;
}


int oslobodiRacune(racunPozicija head) {
	racunPozicija curr = head;
	racunPozicija pom = NULL;

	while (curr != NULL) {
		pom = curr;
		curr = curr->next;
		freeArtikl(pom->artikli);
		free(pom);
	}
	return 0;
}