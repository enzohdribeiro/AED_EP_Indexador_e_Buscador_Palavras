#ifndef ARVORE_BINARIA_H
#define ARVORE_BINARIA_H

#define FALSE 0
#define TRUE 1
#define MAX_LINHAS 2000

#define INDEFINIDO -1
#define ESQUERDO 0
#define DIREITO 1

typedef int Boolean;

typedef struct _no_arvore_ {

	char* palavra;
    int quantidade;
    int* linhas;
    int num_linhas;
    int cap_linhas;
	struct _no_arvore_ * esq;
	struct _no_arvore_ * dir;

} No;

typedef struct {

	No * raiz;
    int total_palavras;
    int comparacoes;

} ArvorePalavra;

ArvorePalavra * cria_arvore();
void destroi_arvore(ArvorePalavra * arvore);
void imprime_arvore(ArvorePalavra * arvore);
No * busca_bin_arvore(ArvorePalavra * arvore, char* e);
Boolean insere_ord_arvore(ArvorePalavra * arvore, char* e, int linha);
Boolean remove_ord_arvore(ArvorePalavra * arvore, No * no);
int altura_arvore(No * no);

void display_arvore(ArvorePalavra * arvore);
void debug_on_arvore();
void debug_off_arvore();

#endif