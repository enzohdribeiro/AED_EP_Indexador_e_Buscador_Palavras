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