#include <stdio.h>
#include "lista_sequencial.h"

int main(){

    Texto * text = cria_lista();
    char linha[TAMANHO_MAXIMO];

    FILE* text_file = fopen("text.txt", "r");
    if (text_file == NULL) {    
        printf("Erro ao abrir o arquivo.\n");
        return 1;
    }

    while (fgets(linha, TAMANHO_MAXIMO, text_file) != NULL)
    {    
        insere(text, linha, text->livre);
    }
    imprime(text);


    destroi_lista(text);
    fclose(text_file);
    return 0;   
}    
