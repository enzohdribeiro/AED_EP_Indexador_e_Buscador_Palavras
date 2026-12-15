#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "lista_sequencial.h"

Texto * cria_lista(){
	
	Texto * lista =  (Texto *) malloc (sizeof(Texto));
	lista->livre = 0;
	lista->capacidade = 16;
	lista->num_linhas = 0;

	lista->linhas = (char**) malloc(sizeof(char*) * lista->capacidade); //inicialmente aloca mem para 16 linhas 
	return lista;
}

void destroi_lista(Texto * lista){
	for(int i = 0; i < lista->livre; i++){
		free(lista->linhas[i]);
	}
	free(lista);
}

int tamanho_lista(Texto * lista){

	return lista->livre;
}

void imprime_lista(Texto * lista){

	int i;

	printf("Lista:\n");

	for(i = 0; i < lista->livre; i++){
		printf(" %s\n", lista->linhas[i]);
	}

	printf("\n");
}

int busca_lista(Texto * lista, char* e){

	int i;

	for(i = 0; i < lista->livre; i++){

		if(strcmp(lista->linhas[i], e) == 0) return i;
	}

	return -1;
}

Boolean insere_lista(Texto * lista, char* e, int indice){

	int i;
	if(indice < 0 || indice > lista->livre) return FALSE;
	if(!(lista->livre < lista->capacidade)){
		lista->capacidade *= 2;
		lista->linhas = (char**) realloc(lista->linhas, sizeof(char*) * lista->capacidade);
	}
	
	for(i = lista->livre; i > indice; i--){
		lista->linhas[i] = lista->linhas[i - 1];
	}

	
	lista->linhas[indice] = malloc(strlen(e) + 1);
	if (lista->linhas[indice] == NULL) return FALSE;
	strcpy(lista->linhas[indice], e);

	lista->livre++;
	lista->num_linhas++;

	return TRUE;
	
}

Boolean remove_linha_lista(Texto * lista, char* e){

	int i;
	int indice = busca_lista(lista, e);

	if(indice >= 0) {

		lista->livre--;

		for(i = indice; i < lista->livre; i++){

			lista->linhas[i] = lista->linhas[i + 1];
		}

		return TRUE;
	}

	return FALSE;
}

