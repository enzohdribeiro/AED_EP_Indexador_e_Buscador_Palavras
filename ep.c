#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "lista_sequencial.h"
#include "indice_palavras.h"
#include "arvore_binaria.h"

ListaPalavras * lista = NULL;   // usado se o indice for lista
ArvorePalavra * arvore = NULL;         // usado se o indice for arvore
long comparacoes = 0;

// letra, numero ou letra acentuada (codigo acima de 127)
int eh_letra(unsigned char c){
    return isalnum(c) || c > 127;
}

// separa as palavras da linha e coloca no indice
void indexa_linha(char * linha, int num_linha){

    char palavra[TAMANHO_MAXIMO];
    int tam = 0;
    int fim = strlen(linha);

    for(int i = 0; i <= fim; i++){
        if(eh_letra(linha[i])){
            palavra[tam++] = tolower((unsigned char) linha[i]);
        }
        else if(tam > 0){
            palavra[tam] = '\0';
            if(lista) insere(lista, palavra, num_linha, &comparacoes);
            else insere_ord_arvore(arvore, palavra, num_linha);
            tam = 0;
        }
    }
}

void buscar(Texto * texto, char * digitada){

    char palavra[256];
    int i, ocorrencias = 0, qtd = 0;
    int * linhas = NULL;
    long comp = 0;

    for(i = 0; digitada[i] != '\0'; i++) palavra[i] = tolower((unsigned char) digitada[i]);
    palavra[i] = '\0';

    if(lista){
        int pos = busca(lista, palavra, &comp);
        if(pos >= 0){
            ocorrencias = lista->palavras[pos].ocorrencias;
            linhas = lista->palavras[pos].linhas;
            qtd = lista->palavras[pos].qtdLinhas;
        }
    }
    else {
        No * no = busca_bin_arvore(arvore, palavra);
        comp = arvore->comparacoes;
        if(no){
            ocorrencias = no->quantidade;
            linhas = no->linhas;
            qtd = no->num_linhas;
        }
    }

    if(qtd > 0){
        printf("Existem %d ocorrências da palavra '%s' na(s) seguinte(s) linha(s):\n", ocorrencias, digitada);
        for(i = 0; i < qtd; i++){
            printf("%05d: %s\n", linhas[i], texto->linhas[linhas[i] - 1]);
        }
    }
    else printf("Palavra '%s' nao encontrada.\n", digitada);

    printf("Numero de comparacoes: %ld\n", comp);
}

int main(int argc, char * argv[]){

    if(argc != 3 || (strcmp(argv[2], "lista") != 0 && strcmp(argv[2], "arvore") != 0)){
        printf("Uso: %s <arquivo> <lista|arvore>\n", argv[0]);
        return 1;
    }

    FILE * arquivo = fopen(argv[1], "r");
    if(arquivo == NULL){
        printf("Erro ao abrir o arquivo.\n");
        return 1;
    }

    if(strcmp(argv[2], "lista") == 0) lista = cria_lista();
    else arvore = cria_arvore();

    Texto * texto = cria_texto();
    char linha[TAMANHO_MAXIMO];

    while(fgets(linha, TAMANHO_MAXIMO, arquivo) != NULL){
        linha[strcspn(linha, "\r\n")] = '\0';
        insere_texto(texto, linha, texto->livre);
        indexa_linha(linha, texto->livre);
    }
    fclose(arquivo);

    printf("Arquivo: '%s'\n", argv[1]);
    printf("Tipo de indice: '%s'\n", argv[2]);
    printf("Numero de linhas no arquivo: %d\n", texto->livre);

    if(lista){
        printf("Total de palavras unicas indexadas: %d\n", lista->num_palavras);
    }
    else {
        printf("Total de palavras unicas indexadas: %d\n", arvore->total_palavras);
        printf("Altura da arvore: %d\n", altura_arvore(arvore->raiz));
        comparacoes = arvore->comparacoes;
    }
    printf("Numero de comparacoes realizadas para a construcao do indice: %ld\n", comparacoes);

    char entrada[300], comando[20], palavra[256], sobra[2];

    while(1){
        printf("> ");
        if(fgets(entrada, sizeof(entrada), stdin) == NULL) break;

        int n = sscanf(entrada, "%19s %255s %1s", comando, palavra, sobra);

        if(n == 1 && strcmp(comando, "fim") == 0) break;

        if(n == 2 && strcmp(comando, "busca") == 0) buscar(texto, palavra);
        else printf("Opcao invalida!\n");
    }

    if(lista) destroi_lista(lista);
    else destroi_arvore(arvore);
    destroi_texto(texto);

    return 0;
}