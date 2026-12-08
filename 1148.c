/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Gabriel Bernardes Cunha
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1148
Data        : 02/12/2026
Objetivo    : Dado grafos e pesos, ver uma rota de menor peso
Dificuldade : Entender a bidireção e ponderação grafal, aplicar Dijkstra.
Uso de IA   : Implementar e adaptar Dijkstra ao problema, entender a regra de tempo zero entre as cidades.
-------------------------------------------------------------------------- */
#include <stdio.h>

void dijkstra(int n, int grafo[505][505], int origem, int dist[], int inf) 
{
    int visitado[505] = {0};

    for (int i = 1; i <= n; i++) 
    {
        dist[i] = inf;
    }
    dist[origem] = 0;

    for (int count = 1; count <= n; count++) 
    {
        int u = -1;
        int menor = inf;

        for (int i = 1; i <= n; i++) 
        {
            if (!visitado[i] && dist[i] < menor) 
            {
                menor = dist[i];
                u = i;
            }
        }

        if (u == -1) 
        {
            break;
        }
        visitado[u] = 1;

        for (int i = 1; i <= n; i++) {
            if (!visitado[i] && grafo[u][i] < inf && dist[u] + grafo[u][i] < dist[i]) 
            {
                dist[i] = dist[u] + grafo[u][i];
            }
        }
    }
}

int main(void) {
    int n, e;
    int inf = 1000000000;
    int grafo[505][505];
    int dist[505];

    while (scanf("%d %d", &n, &e) == 2) 
    {
        if (n == 0 && e == 0) 
        {
            break;
        }

        for (int i = 1; i <= n; i++) 
        {
            for (int j = 1; j <= n; j++) 
            {
                grafo[i][j] = (i == j) ? 0 : inf;
            }
        }

        for (int i = 0; i < e; i++) 
        {
            int x, y, h;
            scanf("%d %d %d", &x, &y, &h);

            if (h < grafo[x][y]) 
            {
                grafo[x][y] = h;
            }

            if (grafo[y][x] < inf) 
            {
                grafo[x][y] = 0;
                grafo[y][x] = 0;
            }
        }

        int k;
        scanf("%d", &k);

        for (int i = 0; i < k; i++) {
            int origem, destino;
            scanf("%d %d", &origem, &destino);

            dijkstra(n, grafo, origem, dist, inf);

            if (dist[destino] < inf) 
                printf("%d\n", dist[destino]);
            else 
                printf("Nao e possivel entregar a carta\n");
        }

        printf("\n");
    }

    return 0;
}
