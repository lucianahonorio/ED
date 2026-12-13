/* TAD Grafo (lista de adjacencia em vetores).
   cria_Grafo, libera_Grafo, insereAresta e removeAresta reaproveitados
   da Aula 12 (Prof. Daniel Faustino) / Backes. menorCaminho_Grafo: autoria da aluna. */
#include <stdlib.h>
#include <stdbool.h>
#include "Grafo.h"
#include "caderninho.h"

#define INF 1000000

struct grafo {
    int eh_ponderado;
    int nro_vert;
    int grau_max;
    int **arestas;
    float **pesos;
    int *grau;
};

Grafo* cria_Grafo(int nro_vert, int grau_max, int eh_ponderado){
    Grafo *gr = (Grafo*) malloc(sizeof(struct grafo));
    if(gr == NULL) return NULL;
    int i;
    gr->nro_vert = nro_vert;
    gr->grau_max = grau_max;
    gr->eh_ponderado = (eh_ponderado != 0) ? 1 : 0;
    gr->grau = (int*) calloc(nro_vert, sizeof(int));
    gr->arestas = (int**) malloc(nro_vert * sizeof(int*));
    for(i = 0; i < nro_vert; i++)
        gr->arestas[i] = (int*) malloc(grau_max * sizeof(int));
    gr->pesos = NULL;
    if(gr->eh_ponderado){
        gr->pesos = (float**) malloc(nro_vert * sizeof(float*));
        for(i = 0; i < nro_vert; i++)
            gr->pesos[i] = (float*) malloc(grau_max * sizeof(float));
    }
    return gr;
}

void libera_Grafo(Grafo* gr){
    if(gr == NULL) return;
    int i;
    for(i = 0; i < gr->nro_vert; i++)
        free(gr->arestas[i]);
    free(gr->arestas);
    if(gr->eh_ponderado){
        for(i = 0; i < gr->nro_vert; i++)
            free(gr->pesos[i]);
        free(gr->pesos);
    }
    free(gr->grau);
    free(gr);
}

int insereAresta(Grafo* gr, int orig, int dest, int eh_digrafo, float peso){
    if(gr == NULL) return 0;
    if(orig < 0 || orig >= gr->nro_vert) return 0;
    if(dest < 0 || dest >= gr->nro_vert) return 0;
    if(gr->grau[orig] == gr->grau_max) return 0;
    gr->arestas[orig][gr->grau[orig]] = dest;
    if(gr->eh_ponderado)
        gr->pesos[orig][gr->grau[orig]] = peso;
    gr->grau[orig]++;
    if(eh_digrafo == 0)
        insereAresta(gr, dest, orig, 1, peso);
    return 1;
}

int removeAresta(Grafo* gr, int orig, int dest, int eh_digrafo){
    if(gr == NULL) return 0;
    if(orig < 0 || orig >= gr->nro_vert) return 0;
    if(dest < 0 || dest >= gr->nro_vert) return 0;
    int i = 0;
    while(i < gr->grau[orig] && gr->arestas[orig][i] != dest)
        i++;
    if(i == gr->grau[orig]) return 0;
    gr->grau[orig]--;
    gr->arestas[orig][i] = gr->arestas[orig][gr->grau[orig]];
    if(gr->eh_ponderado)
        gr->pesos[orig][i] = gr->pesos[orig][gr->grau[orig]];
    if(eh_digrafo == 0)
        removeAresta(gr, dest, orig, 1);
    return 1;
}
// início do meu algoritmo
//achar a menor distancia de condado até o CI testando as cidades
void menorCaminho_Grafo(Grafo *gr, int origem, int *veio, float *km){

    bool ok[gr->nro_vert];
    int c;

    for(c = 0; c < gr->nro_vert; c++){
        km[c] = INF;
        veio[c] = -1;
        ok[c] = false;
    }

    km[origem] = 0;
    CADERNINHO("inicio", origem, km, veio, ok);

    for(int parada = 0; parada < gr->nro_vert; parada++){
        int perto = -1;

        for(c = 0; c < gr->nro_vert; c++){
            if(ok[c] == false && (perto == -1 || km[c] < km[perto])){
                perto = c;
            }
        }

        CADERNINHO("escolhe", perto, km, veio, ok);

        ok[perto] = true;
        CADERNINHO("confirma", perto, km, veio, ok);

        for(int p = 0; p < gr->grau[perto]; p++){
            
            int viz = gr->arestas[perto][p];
            float estrada = gr->pesos[perto][p];

            if(km[perto] + estrada < km[viz]){
                
                km[viz] = km[perto] + estrada;
                veio[viz] = perto;
                CADERNINHO("troca", viz, km, veio, ok);
            }
        }
    }
}

