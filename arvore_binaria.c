#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "arvore_binaria.h"

Boolean __debug__ = FALSE;
void debug_on_arvore() { __debug__ = TRUE; }
void debug_off_arvore() { __debug__ = FALSE; }

#define ROWS 20
#define COLS 80

int display_rec_arvore(char ** buffer, No * no, int level, double h_position){

	char * ptr;
	int i, col, a, b;
	double offset;

	if(no){
		col = (int)(h_position * COLS);
		offset = 1.0 / pow(2, level + 2);

		ptr = buffer[1 + level * 3] + col;
		sprintf(ptr, "%s", no->palavra);
		*(ptr + strlen(ptr)) = ' ';

		if(no->esq || no->dir) *(buffer[2 + level * 3] + col + 1) = '|';

		if(no->esq){
		
			i = (int)((h_position - offset) * COLS);
			*(buffer[3 + level * 3] + 1 + i) = '|';
			i++;
			for(; i <= col; i++) *(buffer[3 + level * 3] + 1 + i) = '-';
		}
		
		if(no->dir){

			for(i = col; i < (int)((h_position + offset) * COLS); i++) *(buffer[3 + level * 3] + 1 + i) = '-';
			*(buffer[3 + level * 3] + 1 + i) = '|';
		}

		a = display_rec_arvore(buffer, no->esq, level + 1, h_position - offset);
		b = display_rec_arvore(buffer, no->dir, level + 1, h_position + offset);

		if(a > b) return a;
		return b;
	}

	return level;
}

void display_no_arvore(No * no){

	int i, j, r;

	char ** buffer = (char **) malloc(ROWS * sizeof(char *));

	for(i = 0; i < ROWS; i++) {

		buffer[i] = (char *) malloc((COLS + 1) * sizeof(char));

		for(j = 0; j < COLS; j++) buffer[i][j] = ' ';
		buffer[i][j] = '\0';
	}

	r = display_rec_arvore(buffer, no, 0, 0.5);

	for(i = 0; i < 3 * r; i++) printf("%s\n", buffer[i]);
	printf("-----------------------------------------------------------------------------------------------\n");

	if(__debug__) getchar();
}

void display_arvore(ArvorePalavra * arvore){

	display_no_arvore(arvore->raiz);
}

ArvorePalavra * cria_arvore(){
    ArvorePalavra * arvore = (ArvorePalavra *) malloc(sizeof(ArvorePalavra));
    arvore->raiz = NULL;
    arvore->total_palavras = 0;
    arvore->comparacoes = 0;
    return arvore;
}

void imprime_rec_arvore(ArvorePalavra * arvore, No * no){
	if(no){
		int i; 
		imprime_rec_arvore(arvore, no->esq);
		printf(" Palavra: %s \n", no->palavra);
		printf(" Quantidade de ocorrencias: %d \n", no->quantidade);
		printf(" Linhas onde a palavra aparece:");
		for(i = 0; i < no->num_linhas; i++){
			printf(" %d", no->linhas[i]);
		}
		printf("\n\n");
		imprime_rec_arvore(arvore, no->dir);
	}
}

void imprime_arvore(ArvorePalavra * arvore){

	printf("\nElementos na arvore:\n");
	imprime_rec_arvore(arvore, arvore->raiz);
	printf("\n");
}

No * busca_bin_rec_arvore(ArvorePalavra * arvore, No * no, char* e){

	if(no){

		if(__debug__) display_no_arvore(no);

		int cmp = strcmp(e, no->palavra);
		arvore->comparacoes++;

		if(cmp == 0) return no;
		if(cmp < 0) return busca_bin_rec_arvore(arvore, no->esq, e);
		return busca_bin_rec_arvore(arvore, no->dir, e);
	}

	return NULL;
}

No * busca_bin_arvore(ArvorePalavra * arvore, char* e){
	arvore->comparacoes = 0;
	return busca_bin_rec_arvore(arvore, arvore->raiz, e);	
}

No * insere_ord_rec_arvore(ArvorePalavra * arvore, No * raiz, char* e, int linha){

	if(raiz){

		int cmp = strcmp(e, raiz->palavra);
		arvore->comparacoes++; 

		if(cmp != 0){

			if(cmp < 0) raiz->esq = insere_ord_rec_arvore(arvore, raiz->esq, e, linha);
			else raiz->dir = insere_ord_rec_arvore(arvore, raiz->dir, e, linha);
		} else {

			raiz->quantidade++;

			if (raiz->linhas[raiz->num_linhas - 1] != linha) {
                raiz->linhas[raiz->num_linhas] = linha;
                raiz->num_linhas++;
            }
		}

		return raiz;
	}

	No * novo = (No *) malloc(sizeof(No));
	
	novo->palavra = (char *) malloc((strlen(e) + 1) * sizeof(char));
    strcpy(novo->palavra, e);
	novo->quantidade = 1;
	novo->linhas = (int *) malloc(MAX_LINHAS * sizeof(int));
    novo->linhas[0] = linha;
	novo->num_linhas = 1;
	novo->esq = novo->dir = NULL;

	arvore->total_palavras++;

	return novo;
}

Boolean insere_ord_arvore(ArvorePalavra * arvore, char* e, int linha){

	arvore->raiz = insere_ord_rec_arvore(arvore, arvore->raiz, e, linha);

	return TRUE;
}

No * encontra_menor_arvore(No * raiz){

	if(raiz->esq) return encontra_menor_arvore(raiz->esq);
	
	return raiz;
}

No * encontra_maior_arvore(No * raiz){

	if(raiz->dir) return encontra_maior_arvore(raiz->dir);
	
	return raiz;
}

No * encontra_pai_ord_arvore(No * raiz, No * no){

	if(raiz){

		int cmp = strcmp(no->palavra, raiz->palavra);

		if(raiz->esq == no) return raiz;
		if(raiz->dir == no) return raiz;
		if(cmp < 0) return encontra_pai_ord_arvore(raiz->esq, no);
		if(cmp > 0) return encontra_pai_ord_arvore(raiz->dir, no);
	}
		
	return NULL;
}

Boolean remove_ord_arvore(ArvorePalavra * arvore, No * no){

	Boolean retorno;
	char* valor_promovido;

	No * a_remover;
	No * pai;

	if(no){

		if(no->dir || no->esq){

			a_remover = no->dir ? encontra_menor_arvore(no->dir) : encontra_maior_arvore(no->esq);
			valor_promovido = a_remover->palavra;
			retorno = remove_ord_arvore(arvore, a_remover);
			no->palavra = valor_promovido;
			return retorno;
		}
		else{
			pai = encontra_pai_ord_arvore(arvore->raiz, no);
			
			if(pai){
				if(pai->esq == no) pai->esq = NULL;
				if(pai->dir == no) pai->dir = NULL;
			}
			else{
				arvore->raiz = NULL;
			}

			free(no->palavra);
			free(no->linhas);
			free(no);
			return TRUE;
		}
	}

	return FALSE;
}

int max_arvore(int a, int b) { return a > b ? a : b; } 

int altura_arvore(No * no){

	if(no) {

		return max_arvore(altura_arvore(no->esq), altura_arvore(no->dir)) + 1;
	}
	
	return -1;
}

static void destroi_rec_arvore(No * no){
    if(no){
        destroi_rec_arvore(no->esq);
        destroi_rec_arvore(no->dir);
        free(no->palavra);
        free(no->linhas);
        free(no);
    }
}

void destroi_arvore(ArvorePalavra * arvore){
    destroi_rec_arvore(arvore->raiz);
    free(arvore);
}