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

/* Arquivo mapa/passos_debug.txt, aberto (e zerado) no primeiro passo.
   Devolve NULL se a variavel de ambiente CADERNINHO_SEM_ARQUIVO existir
   ou se a pasta mapa/ nao estiver na pasta atual. */
FILE *caderninho_arquivo(void);

#ifdef MAPA
/* Imprime: #PASSO <linha> <acao> <cidade> | dist... | ant... | visitado...
   na tela e no arquivo mapa/passos_debug.txt (o mapa acompanha esse arquivo
   quando voce roda linha por linha no depurador do VS Code).
   Funciona com qualquer tipo de vetor (float/int, bool/int).
   __LINE__ diz ao mapa em que linha do codigo o passo aconteceu. */
#define CADERNINHO(acao, cidade, dist, ant, visitado) do {                      \
    FILE *saidas_[2];                                                         \
    int c_, k_, n_ = gr->nro_vert;                                            \
    saidas_[0] = stdout;                                                      \
    saidas_[1] = caderninho_arquivo();                                        \
    for(k_ = 0; k_ < 2; k_++) {                                               \
        FILE *o_ = saidas_[k_];                                               \
        if(o_ == NULL) continue;                                              \
        fprintf(o_, "#PASSO %d %s %d |", __LINE__, (acao), (int)(cidade));    \
        for(c_ = 0; c_ < n_; c_++) {                                          \
            if((dist)[c_] >= 1000000) fprintf(o_, " inf");                    \
            else fprintf(o_, " %g", (double)(dist)[c_]);                      \
        }                                                                     \
        fprintf(o_, " |");                                                    \
        for(c_ = 0; c_ < n_; c_++) fprintf(o_, " %d", (int)(ant)[c_]);        \
        fprintf(o_, " |");                                                    \
        for(c_ = 0; c_ < n_; c_++) fprintf(o_, " %d", (visitado)[c_] ? 1 : 0);\
        fprintf(o_, "\n");                                                    \
        fflush(o_);                                                           \
    }                                                                         \
} while(0)
#else
#define CADERNINHO(acao, cidade, dist, ant, visitado) ((void)0)
#endif

#endif
