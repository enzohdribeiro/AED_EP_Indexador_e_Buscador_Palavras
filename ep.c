#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "lista_sequencial.h"
#include "arvore_binaria.h"

int main(){

    Texto * text = cria_lista();
    char linha[TAMANHO_MAXIMO];

    Palavra * palavra = cria_arvore();

    FILE* text_file = fopen("text.txt", "r");
    if (text_file == NULL) {    
        printf("Erro ao abrir o arquivo.\n");
        return 1;
    }

    while (fgets(linha, TAMANHO_MAXIMO, text_file) != NULL)
    {    
        linha[strcspn(linha, "\r\n")] = '\0'; //remove o \n do final da linha
        insere_lista(text, linha, text->livre);
    }
    imprime_lista(text);

    for (int i = 0; i < text->livre; i++) {
        char nova_palavra[256];
        int posicao_letra = 0;

        for (int j = 0; text->linhas[i][j] != '\0'; j++) {
            
            //se for letra colocar em minusculo
            if (isalpha(text->linhas[i][j])) {
                nova_palavra[posicao_letra++] = tolower(text->linhas[i][j]);
            } 
            //se achou espaco, pontuacao ou hifen adiciona a palavra
            else if (posicao_letra > 0) {
                nova_palavra[posicao_letra] = '\0';
                insere_ord_arvore(palavra, nova_palavra, i + 1);
                posicao_letra = 0; 
            }
        }

        //se a linha terminou, adiciona a ultima palavra
        if (posicao_letra > 0) {
            nova_palavra[posicao_letra] = '\0';
            insere_ord_arvore(palavra, nova_palavra, i + 1);
        }
    }
    imprime_arvore(palavra);

    destroi_lista(text);
    fclose(text_file);
    return 0;   
}    
