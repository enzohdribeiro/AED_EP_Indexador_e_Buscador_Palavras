#define FALSE 0
#define TRUE 1
#define TAMANHO_MAXIMO 100000

typedef int Boolean;
typedef int Elemento;

typedef struct {

	char** linhas;
	int livre;
	int num_linhas;
	int capacidade;

} Texto;

Texto * cria_lista();
void destroi_lista(Texto * lista);
int tamanho(Texto * lista);
void imprime(Texto * lista);
int busca(Texto * lista, char* e);
Boolean insere(Texto * lista, char* e, int indice);
Boolean remove_linha(Texto * lista, char* e);

