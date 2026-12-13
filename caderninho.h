/* caderninho.h: mostra o "caderninho" (km, veio de, confirmada) a cada passo,
   para o mapa animado (pasta mapa/) desenhar a viagem da Luciana.
   NAO faz parte do algoritmo: so imprime. So imprime algo se o programa
   for compilado com -DMAPA; sem isso, CADERNINHO(...) nao faz nada.

   Uso, dentro da funcao do Dijkstra (que tem o ponteiro gr):
       CADERNINHO("escolhe", perto, km, veio, ok);
   acao: "inicio", "escolhe", "confirma" ou "troca"; cidade: o vertice do passo;
   depois, os tres vetores do caderninho: distancias, anterior e visitado
   (com os nomes que voce usou). */
#ifndef CADERNINHO_H
#define CADERNINHO_H

#include <stdio.h>
#include <stdbool.h>

void mostra_caderninho(int linha, const char *acao, int cidade,
                       int n, float *dist, int *ant, bool *visitado);

#ifdef MAPA
/* Imprime: #PASSO <linha> <acao> <cidade> | dist... | ant... | visitado...
   Funciona com qualquer tipo de vetor (float/int, bool/int).
   __LINE__ diz ao mapa em que linha do codigo o passo aconteceu. */
#define CADERNINHO(acao, cidade, dist, ant, visitado) do {                      \
    int c_, n_ = gr->nro_vert;                                                \
    printf("#PASSO %d %s %d |", __LINE__, (acao), (int)(cidade));             \
    for(c_ = 0; c_ < n_; c_++) {                                              \
        if((dist)[c_] >= 1000000) printf(" inf");                             \
        else printf(" %g", (double)(dist)[c_]);                               \
    }                                                                         \
    printf(" |");                                                             \
    for(c_ = 0; c_ < n_; c_++) printf(" %d", (int)(ant)[c_]);                 \
    printf(" |");                                                             \
    for(c_ = 0; c_ < n_; c_++) printf(" %d", (visitado)[c_] ? 1 : 0);         \
    printf("\n");                                                             \
    fflush(stdout);                                                           \
} while(0)
#else
#define CADERNINHO(acao, cidade, dist, ant, visitado) ((void)0)
#endif

#endif
