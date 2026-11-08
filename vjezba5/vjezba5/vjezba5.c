#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef struct Stack* Position;
typedef struct Stack {
	int broj;
	Position next;
}stack;


int Push(Position head, int broj) {
	Position newP = (Position)malloc(sizeof(stack));

	if (newP == NULL) {
		printf("greska pri alokaciji!\n");
		return -1;
	}

	newP -> broj = broj;
	newP->next = head->next;
	head->next = newP;

	return 0;
}

int Pop(Position head, int* broj) {
	Position pom = head->next;

	if (pom == NULL) {
		printf("stog je prazan!\n");
		return -1;
	}
	
	*broj = pom->broj;
	head->next = pom->next;
	free(pom);

	return 0;
}

int izracunajIzDat(Position head) {
	char buffer[50];
	int a;
	int b;
	int broj;
	char operator;
	int i;

	FILE* fp = fopen("dat5.txt", "r");
	if (fp == NULL) {
		printf("greska pri alokaciji memorije datoteke!\n");
		return -1;
	}

	if (fgets(buffer, sizeof(buffer), fp) == NULL) {
		fclose(fp);
		return -1;
	}
	fclose(fp);

	for (i = 0; buffer[i] != '\0'; i++) {
		if (buffer[i] == ' ' || buffer[i] == '\n') {
			continue;
		}
		if (buffer[i] >= '0' && buffer[i] <= '9') {
			broj = buffer[i] - '0';
			Push(head, broj);
		}
		else {
			operator=buffer[i];

			if (Pop(head, &b) != 0) {
				return -1;
			}
			if (Pop(head, &a) != 0) {
				return -1;
			}

			switch (operator) {
			case '+':
				broj = a + b;
				break;
			case '-':
				broj = a - b;
				break;
			case '*':
				broj = a * b;
				break;
			case '/':
				if (b == 0) {
					printf("ne moze se dijeliti s nulom!\n");
					return -1;
				}
				broj = a / b;
				break;
			}

			if (Push(head, broj) != 0) {
				return -1;
			}
		}
	}

	if (head->next == NULL || head->next->next != NULL) {
		printf("nevazeci izraz!\n");
		return -1;
	}

	return head->next->broj;
}

int deleteStack(Position head) {
	Position pom;

	while (head->next != NULL) {
		pom = head->next;
		head->next = pom->next;
		free(pom);
	}
	return 0;
}

int main() {

	stack head = {
		.broj = 0,
		.next = NULL
	};

	int rezultat;
	rezultat = izracunajIzDat(&head);
	printf("rezultat je: %d\n", rezultat);

	deleteStack(&head);

	return 0;
}