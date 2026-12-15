#define FALSE 0
#define TRUE 1
#define TAMANHO_MAXIMO 100000

typedef int Boolean;

typedef struct {

	char** linhas;
	int livre;
	int num_linhas;
	int capacidade;

} Texto;

Texto * cria_lista();
void destroi_lista(Texto * lista);
int tamanho_lista(Texto * lista);
void imprime_lista(Texto * lista);
int busca_lista(Texto * lista, char* e);
Boolean insere_lista(Texto * lista, char* e, int indice);
Boolean remove_linha_lista(Texto * lista, char* e);

