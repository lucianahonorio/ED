/* caderninho.c: imprime uma linha por passo, no formato que o mapa le:
   #PASSO <linha> <acao> <cidade> | dist... | ant... | visitado...
   Distancia >= 1000000 (o INF do Grafo.c) sai como "inf". */
#include <stdio.h>
#include <stdlib.h>
#include "caderninho.h"

void mostra_caderninho(int linha, const char *acao, int cidade,
                       int n, float *dist, int *ant, bool *visitado){
    int c;
    if(dist == NULL || ant == NULL || visitado == NULL) return;
    printf("#PASSO %d %s %d |", linha, acao, cidade);
    for(c = 0; c < n; c++){
        if(dist[c] >= 1000000) printf(" inf");
        else printf(" %g", dist[c]);
    }
    printf(" |");
    for(c = 0; c < n; c++) printf(" %d", ant[c]);
    printf(" |");
    for(c = 0; c < n; c++) printf(" %d", visitado[c] ? 1 : 0);
    printf("\n");
    fflush(stdout);
}

FILE *caderninho_arquivo(void){
    static FILE *arq = NULL;
    static int tentou = 0;
    if(!tentou){
        tentou = 1;
        if(getenv("CADERNINHO_SEM_ARQUIVO") == NULL)
            arq = fopen("mapa/passos_debug.txt", "w");
    }
    return arq;
}
