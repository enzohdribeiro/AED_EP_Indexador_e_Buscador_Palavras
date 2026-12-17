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

Texto * cria_texto();
void destroi_texto(Texto * texto);
int tamanho_texto(Texto * texto);
void imprime_texto(Texto * texto);
int busca_texto(Texto * texto, char* e);
Boolean insere_texto(Texto * texto, char* e, int indice);
Boolean remove_linha(Texto * texto, char* e);

