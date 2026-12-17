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

#define FALSE 0
#define TRUE 1
#define TAMANHO_MAXIMO 100000

typedef int Boolean;
typedef int Elemento;

typedef struct {

    char* palavra;
    int livre;
    int ocorrencias;
    int* linhas;       // só os NÚMEROS das linhas (ex.: 1, 3, 6, 8). é um vetor que guarda as linhas em que a palavra aparece. A posição 0 do vetor é a linha 1, a posição 1 é a linha 2, e assim por diante.
    int qtdLinhas;
    int capLinhas;

} Palavra;

typedef struct {

    Palavra* palavras;
    int livre;
    int num_palavras;
    int capacidade;

} ListaPalavras;

void inicializa_palavra(Palavra * p, char* texto, int numLinha);
void inicializa_lista(ListaPalavras * lista);

ListaPalavras * cria_lista();
void destroi_lista(ListaPalavras * lista);
int tamanho(ListaPalavras * lista);
void imprime(ListaPalavras * lista);
int busca(ListaPalavras * lista, char* e, long* comparacoes);
Boolean insere(ListaPalavras * lista, char* e, int indice, long* comparacoes);
Boolean remove_Palavras(ListaPalavras * lista, char* e);

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "indice_palavras.h"

void inicializa_palavra(Palavra * p, char* texto, int numLinha){

    p->livre = 0;
    p->ocorrencias = 1;
    p->palavra = (char*) malloc(strlen(texto) + 1);
    strcpy(p->palavra, texto);

    p->capLinhas = 4;
    p->linhas = (int*) malloc(sizeof(int) * p->capLinhas);
    p->linhas[0] = numLinha;
    p->qtdLinhas = 1;
}

void inicializa_lista(ListaPalavras * lista){

    lista->livre = 0;
    lista->num_palavras = 0;
    lista->capacidade = 16;
    lista->palavras = (Palavra*) malloc(sizeof(Palavra) * lista->capacidade);
}

ListaPalavras * cria_lista(){

    ListaPalavras * lista = (ListaPalavras *) malloc (sizeof(ListaPalavras));
    inicializa_lista(lista);
    return lista;
}

void destroi_lista(ListaPalavras * lista){
    for(int i = 0; i < lista->livre; i++){
        free(lista->palavras[i].palavra);
        free(lista->palavras[i].linhas);
    }
    free(lista->palavras);
    free(lista);
}

int tamanho(ListaPalavras * lista){

    return lista->livre;
}

void imprime(ListaPalavras * lista){

    int i;

    printf("Lista:");

    for(i = 0; i < lista->livre; i++){
        printf(" %s", lista->palavras[i].palavra);
    }

    printf("\n");
}

int busca(ListaPalavras * lista, char* e, long* comparacoes){

    int i;

    for(i = 0; i < lista->livre; i++){

        (*comparacoes)++;
        if(strcmp(lista->palavras[i].palavra, e) == 0) return i;
    }

    return -1;
}

Boolean insere(ListaPalavras * lista, char* e, int indice, long* comparacoes){

    int pos = busca(lista, e, comparacoes);

    if(pos >= 0){
        Palavra * p = &lista->palavras[pos];
        p->ocorrencias++;

        if(p->linhas[p->qtdLinhas - 1] == indice) return TRUE;

        if(p->qtdLinhas == p->capLinhas){
            p->capLinhas *= 2;
            p->linhas = (int*) realloc(p->linhas, sizeof(int) * p->capLinhas);
        }
        p->linhas[p->qtdLinhas++] = indice;

        return TRUE;
    }

    if(!(lista->livre < lista->capacidade)){
        lista->capacidade *= 2;
        lista->palavras = (Palavra*) realloc(lista->palavras, sizeof(Palavra) * lista->capacidade);
    }

    inicializa_palavra(&lista->palavras[lista->livre], e, indice);
    if (lista->palavras[lista->livre].palavra == NULL) return FALSE;

    lista->livre++;
    lista->num_palavras++;

    return TRUE;

}

Boolean remove_Palavras(ListaPalavras * lista, char* e){

    int i;
    long comparacoes = 0;
    int indice = busca(lista, e, &comparacoes);

    if(indice >= 0) {
        free(lista->palavras[indice].palavra);
        free(lista->palavras[indice].linhas);
        lista->livre--;
        lista->num_palavras--;
        for(i = indice; i < lista->livre; i++){

            lista->palavras[i] = lista->palavras[i + 1];
        }

        return TRUE;
    }

    return FALSE;
}