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

    for(int v = 0; v < n; v++){

        if(dist[v] >= 1000000){
            printf("%s: sem caminho\n", nome[v]);
            continue;
        }

        printf("%s: %g km | ", nome[v], dist[v]);

        int rota[n];
        int tam = 0;
        for(int c = v; c != -1; c = ant[c]){
            rota[tam] = c;
            tam++;
        }

        for(int k = tam - 1; k >= 0; k--){
            printf("%s", nome[rota[k]]);
            if(k > 0) printf(" -> ");
        }
        printf("\n");
    }

    free(ant);
    free(dist);
    free(nome);
    libera_Grafo(gr);
    return 0;
}
