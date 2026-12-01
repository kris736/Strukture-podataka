#include "artikl.h"

artiklPozicija dodajArtikl(artiklPozicija head, char* naziv, int broj, double cijena){
	artiklPozicija new = NULL;
	artiklPozicija curr = NULL;

	new = (artiklPozicija)malloc(sizeof(artikl));
	if (new == NULL) {
		printf("greska pri alokaciji memorije!\n");
		return head;
	}

	strcpy(new->naz, naziv);
	new->broj = broj;
	new->cijena = cijena;
	new->next = NULL;

	if (head == NULL || strcmp(new->naz, head->naz) < 0) {
		new->next = head;
		return new;
	}

	curr = head;

	while (curr->next != NULL && strcmp(curr->next->naz, new->naz) < 0) {
		curr = curr->next;
	}

	new->next = curr->next;
	curr->next = new;

	return head;
	}

int freeArtikl(artiklPozicija head) {
	artiklPozicija pom = NULL;

	while (head != NULL) {
		pom = head;
		head = head->next;
		free(pom);
	}
	return 0;
}
