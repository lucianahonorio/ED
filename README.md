# A rota da Luciana: algoritmo de Dijkstra em C

| | |
|---|---|
| **Aluna** | Luciana ______________________ |
| **Matrícula** | ______________ |
| **Disciplina** | Estrutura de Dados I (2026.2), UFPB · Prof. Daniel Faustino Lacerda de Souza |
| **Algoritmo escolhido** | 9. Dijkstra |
| **Vídeo** | (link do vídeo aqui) |

O programa lê um grafo ponderado (pesos ≥ 0) e um vértice de origem, e mostra a
menor distância e o caminho da origem até cada vértice.

## Arquivos

| Arquivo | O que é |
|---|---|
| `Grafo.h` | Interface do TAD Grafo (protótipos) |
| `Grafo.c` | Implementação do TAD (lista de adjacência) e a função `menorCaminho_Grafo` (Dijkstra) |
| `main.c` | Lê a entrada, chama o Dijkstra e imprime distâncias e caminhos |
| `exemplo.txt` | Entrada de exemplo (a do vídeo) |
| `caderninho.h` / `caderninho.c` | Opcional: imprime o "caderninho" a cada passo para o mapa animado |
| `mapa/index.html` | Opcional: mapa animado usado no vídeo |
| `ao_vivo.py` | Opcional: recompila e atualiza o mapa sozinho a cada alteração no código |

## Compilar

```
gcc -Wall -std=c99 -o dijkstra main.c Grafo.c caderninho.c
```

## Executar

```
./dijkstra < exemplo.txt
```

Ou digitando a entrada direto no terminal: `./dijkstra`.

## Formato da entrada

```
N M D              N = número de vértices (cidades), M = número de arestas (estradas),
                   D = 0 para grafo não direcionado, 1 para direcionado
nome0 ... nomeN-1  N nomes, sem espaço (use _ no lugar do espaço)
u v peso           M linhas: aresta de u para v com esse peso (peso >= 0)
origem             número do vértice de partida
```

Os vértices são numerados de 0 a N-1, na ordem dos nomes. Se D = 0, cada aresta
vale nos dois sentidos.

## Exemplo

`exemplo.txt`: Luciana sai de Condado (PE) e quer chegar ao CI da UFPB.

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

Saída esperada:
<!-- luci: deixe este bloco igual ao que o seu programa imprime -->

```
Condado: 0 km | Condado
Goiana: 20 km | Condado -> Goiana
Itambe: 15 km | Condado -> Itambe
Pedras_de_Fogo: 20 km | Condado -> Itambe -> Pedras_de_Fogo
CI: 75 km | Condado -> Itambe -> Pedras_de_Fogo -> CI
```

O caminho direto por Goiana (20 + 60 = 80 km) perde para o caminho por Itambé e
Pedras de Fogo (15 + 5 + 55 = 75 km).

## Complexidade

Com o vetor de distâncias e a busca linear pelo vértice aberto mais perto:
**O(V²)**, sendo V o número de vértices. O laço externo roda V vezes e, a cada
volta, a busca pelo mais perto percorre os V vértices; a atualização das
vizinhas soma O(E) no total, e E ≤ V².

## Mapa animado (opcional, usado no vídeo)

O mapa em `mapa/index.html` desenha a viagem passo a passo a partir da saída do
programa. Para isso, a função do Dijkstra chama `CADERNINHO("acao", cidade, km, veio, ok)`
nos pontos que quero mostrar. Sem a opção `-DMAPA` essas chamadas não fazem
nada, então o programa normal não muda.

Modo ao vivo (precisa de Python 3 e gcc):

```
python3 ao_vivo.py            # abre http://localhost:8000/mapa/
```

Modo manual:

```
gcc -Wall -std=c99 -DMAPA -o dijkstra_mapa main.c Grafo.c caderninho.c
./dijkstra_mapa < exemplo.txt > mapa/passos.txt
```

Depois, no mapa: ⚙️ → abrir `passos.txt`, `Grafo.c` e `exemplo.txt`.

## Origem do código

- `cria_Grafo`, `libera_Grafo`, `insereAresta` e `removeAresta` (`Grafo.h` e
  `Grafo.c`) foram reaproveitados da Aula 12 do Prof. Daniel Faustino
  (repositório `exemplosed1`), baseados no TAD grafo do livro *Estrutura de
  Dados Descomplicada*, de André Backes.
- A função `menorCaminho_Grafo` (Dijkstra) e a impressão dos caminhos no
  `main.c` foram escritas por mim.
- O mapa animado (`mapa/`, `caderninho.*`, `ao_vivo.py`) é só apoio visual para
  o vídeo e não faz parte do algoritmo. A página HTML do mapa (`mapa/index.html`)
  foi feita com ajuda de IA (Claude).

## Referências

- BACKES, André. *Estrutura de Dados Descomplicada em Linguagem C*, seção 10.5.3.
- SEDGEWICK, R.; WAYNE, K. *Algorithms*, 4ª ed., seção 4.4.
