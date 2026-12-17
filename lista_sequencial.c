#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "lista_sequencial.h"

Texto * cria_texto(){
	
	Texto * lista =  (Texto *) malloc (sizeof(Texto));
	lista->livre = 0;
	lista->capacidade = 16;
	lista->num_linhas = 0;

	lista->linhas = (char**) malloc(sizeof(char*) * lista->capacidade); //inicialmente aloca mem para 16 linhas 
	return lista;
}

void destroi_texto(Texto * lista){
	for(int i = 0; i < lista->livre; i++){
		free(lista->linhas[i]);
	}
	free(lista->linhas);
	free(lista);
}

int tamanho_texto(Texto * lista){
	
	return lista->livre;
}

void imprime_texto(Texto * lista){

	int i;

	printf("Lista:");

	for(i = 0; i < lista->livre; i++){
		printf(" %s", lista->linhas[i]);
	}

	printf("\n");
}

int busca_texto(Texto * lista, char* e){

	int i;

	for(i = 0; i < lista->livre; i++){

		if(strcmp(lista->linhas[i], e) == 0) return i;
	}

	return -1;
}

Boolean insere_texto(Texto * texto, char* e, int indice){

	int i;
	if(indice < 0 || indice > texto->livre) return FALSE;
	if(!(texto->livre < texto->capacidade)){
		texto->capacidade *= 2;
		texto->linhas = (char**) realloc(texto->linhas, sizeof(char*) * texto->capacidade);
	}
	
	for(i = texto->livre; i > indice; i--){
		texto->linhas[i] = texto->linhas[i - 1];
	}

	
	texto->linhas[indice] = malloc(strlen(e) + 1);
	if (texto->linhas[indice] == NULL) return FALSE;
	strcpy(texto->linhas[indice], e);

	texto->livre++;
	texto->num_linhas++;

	return TRUE;
	
}

Boolean remove_linha(Texto * texto, char* e){

	int i;
	int indice = busca_texto(texto, e);

	if(indice >= 0) {
		free(texto->linhas[indice]);
		texto->livre--;
		texto->num_linhas--;
		for(i = indice; i < texto->livre; i++){

			texto->linhas[i] = texto->linhas[i + 1];
		}

		return TRUE;
	}

	return FALSE;
}
