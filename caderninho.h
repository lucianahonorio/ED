/* caderninho.h: mostra o "caderninho" (dist, ant, visitado) a cada passo,
   para o mapa animado (pasta mapa/) desenhar a viagem da Luciana.
   NAO faz parte do algoritmo: so imprime. So imprime algo se o programa
   for compilado com -DMAPA; sem isso, CADERNINHO(...) nao faz nada. */
#ifndef CADERNINHO_H
#define CADERNINHO_H

#include <stdbool.h>

void mostra_caderninho(int linha, const char *acao, int cidade,
                       int n, float *dist, int *ant, bool *visitado);

#ifdef MAPA
/* Usa os nomes das variaveis da funcao do Dijkstra: gr, dist, ant, visitado.
   __LINE__ diz ao mapa em que linha do codigo o passo aconteceu. */
#define CADERNINHO(acao, cidade) \
    mostra_caderninho(__LINE__, (acao), (cidade), gr->nro_vert, dist, ant, visitado)
#else
#define CADERNINHO(acao, cidade) ((void)0)
#endif

#endif
