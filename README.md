# AED_EP_Indexador_e_Buscador_Palavras
Indexador e buscador de palavras otimizado. Exercício de Algoritmos e Estrutura de Dados I para comparar performance entre listas e árvores.

## Compilação 
```text
gcc -std=c11 -o ep ep.c lista_sequencial.c lista_palavras.c arvore_binaria.c -lm
```

## Execução
```text
./ep <arquivo.txt> <estrutura>
```

Exemplo utilizando o conto “O Espelho” e a estrutura árvore: 

```text
./ep machado.txt arvore
```
