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