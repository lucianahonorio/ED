#include <stdio.h>
#include <stdlib.h>
#include "Grafo.h"

#define MAX_NOME 50

int main(void){
    int n, m, eh_digrafo;
    if(scanf("%d %d %d", &n, &m, &eh_digrafo) != 3) return 1;

    char (*nome)[MAX_NOME] = malloc(n * sizeof *nome);
    for(int v = 0; v < n; v++)
        scanf("%49s", nome[v]);

    Grafo *gr = cria_Grafo(n, n, 1);
    for(int k = 0; k < m; k++){
        int orig, dest;
        float peso;
        scanf("%d %d %f", &orig, &dest, &peso);
        insereAresta(gr, orig, dest, eh_digrafo, peso);
    }

    int inicio;
    scanf("%d", &inicio);

    int *ant = malloc(n * sizeof(int));
    float *dist = malloc(n * sizeof(float));
    menorCaminho_Grafo(gr, inicio, ant, dist);

    /* PROXIMO PASSO (com a Luciana): mostrar distancia e caminho de cada cidade,
       lendo o vetor ant de tras pra frente */

    free(ant);
    free(dist);
    free(nome);
    libera_Grafo(gr);
    return 0;
}
