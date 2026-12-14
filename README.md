# Dijkstra em C: de Condado ao CI da UFPB

- **Aluna:** Luciana Vitória Honório do Nascimento
- **Matrícula:** 20250113940
- **Disciplina:** Estrutura de Dados I (2026.2), UFPB, Prof. Daniel Faustino Lacerda de Souza
- **Algoritmo:** 9. Dijkstra
- **Vídeo:** https://youtu.be/87uDfabvBm4

O programa lê um grafo com pesos (km, sempre ≥ 0) e uma cidade de origem, e
mostra a menor distância e o caminho até cada cidade.

## Compilar e executar

```
gcc -Wall -std=c99 -o dijkstra main.c Grafo.c caderninho.c
./dijkstra < exemplo.txt
```

## Entrada

```
N M D        N cidades, M estradas, D = 0 (mão dupla) ou 1 (mão única)
nomes        N nomes sem espaço (use _ no lugar do espaço)
u v km       M linhas, uma por estrada
origem       número da cidade de partida
```

As cidades são numeradas de 0 a N-1, na ordem dos nomes.

## Exemplo

`exemplo.txt`:

```
5 6 0
Condado Goiana Itambe Pedras_de_Fogo CI
0 1 20
0 2 15
2 1 25
2 3 5
1 4 60
3 4 55
0
```

Saída:

```
Condado: 0 km | Condado
Goiana: 20 km | Condado -> Goiana
Itambe: 15 km | Condado -> Itambe
Pedras_de_Fogo: 20 km | Condado -> Itambe -> Pedras_de_Fogo
CI: 75 km | Condado -> Itambe -> Pedras_de_Fogo -> CI
```

Por Goiana daria 80 km (20 + 60). Por Itambé e Pedras de Fogo dá 75 (15 + 5 + 55).
Se alguma cidade não tiver estrada que chegue nela, aparece `sem caminho`.

## Complexidade

O(V²). O laço de fora roda uma vez por cidade, e em cada volta procuro a
cidade aberta mais perto olhando as V cidades. Atualizar as vizinhas soma
O(E) no total, e E ≤ V².

## Arquivos

- `Grafo.h` / `Grafo.c`: TAD Grafo (lista de adjacência) e o Dijkstra (`menorCaminho_Grafo`).
- `main.c`: lê a entrada e imprime as distâncias e os caminhos.
- `caderninho.h` / `caderninho.c`, `mapa/`, `ao_vivo.py`: só para o vídeo
  (mapa animado). Sem `-DMAPA`, o `CADERNINHO(...)` não faz nada.

Para ver o mapa: `python3 ao_vivo.py` e abrir o endereço que ele mostrar
(`http://localhost:8000/mapa/` ou a próxima porta livre).

## Autoria

- **TAD Grafo** (`Grafo.h` e `cria_Grafo`, `libera_Grafo`, `insereAresta`,
  `removeAresta`): adaptado da Aula 12 do Prof. Daniel Faustino (repositório
  `exemplosed1`), baseado no livro de André Backes.
- **`menorCaminho_Grafo` (o Dijkstra)**: escrita por mim.
- **Com ajuda de IA (Claude)**: a página HTML que mostra o mapa e o caderninho
  no vídeo (`mapa/index.html`). Ela só desenha os passos para a
  apresentação e não faz parte do algoritmo.

## Referências

- BACKES, André. *Estrutura de Dados Descomplicada em Linguagem C*, seção 10.5.3.
- SEDGEWICK, R.; WAYNE, K. *Algorithms*, 4ª ed., seção 4.4.
