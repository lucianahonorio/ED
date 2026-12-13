/* TAD Grafo: interface reaproveitada da Aula 12 (Prof. Daniel Faustino)
   e do livro "Estrutura de Dados Descomplicada" (Andre Backes). */
#ifndef GRAFO_H
#define GRAFO_H

typedef struct grafo Grafo;

Grafo* cria_Grafo(int nro_vert, int grau_max, int eh_ponderado);
void   libera_Grafo(Grafo* gr);
int    insereAresta(Grafo* gr, int orig, int dest, int eh_digrafo, float peso);
int    removeAresta(Grafo* gr, int orig, int dest, int eh_digrafo);

/* Dijkstra: implementado pela aluna */
void menorCaminho_Grafo(Grafo *gr, int inicio, int *ant, float *dist);

#endif
