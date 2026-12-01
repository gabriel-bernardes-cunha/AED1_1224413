/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Gabriel Bernardes Cunha
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1123
Data        : 01/12/2026
Objetivo    : Dado grafos e pesos, ver uma rota de menor peso
Dificuldade : Entender a bidireção e ponderação grafal, aplicar Dijkstra.
Uso de IA   : Entender e implementar Dijkstra, realizar o grafo, entender o problema, fazer scanf do grafo certo
-------------------------------------------------------------------------- */
#include <stdio.h>

void Dijkstra(int n, int grafo[][n], int origem, int dist[])
{
    int visitado[n];

    for (int i = 0; i < n; i++)
    {
        visitado[i] = 0; // A priori ninguém foi visitado;
        dist[i] = 99999;   // Distância infinita.
        // dist é dado em "pedágios".
    }

    dist[origem] = 0;

    for (int i = 0; i < n; i++)
    {
        // Menor custo para cada cidade:

        int menor_dist = 99999; // A priori, a distância é infinita.
        int z = -1;           // A priori, não há candidatas.

        for (int j = 0; j < n; j++)
        {
            if (!visitado[j] && dist[j] < menor_dist)
            {
                menor_dist = dist[j];
                z = j;
            }
        }

        if (z == -1 || menor_dist == 99999)
            break;

        visitado[z] = 1;

        for (int j = 0; j < n; j++)
        {
            if (visitado[j])
                continue;

            int p = grafo[z][j];

            if (p != 99999 && dist[z] + p < dist[j])
            {
                dist[j] = dist[z] + p;
            }
        }
    }

    return;
}

int main()
{
    int n_cidades_total, n_estradas, n_cidades_rota, cidade_conserto;
    while (1)
    {
        scanf("%d %d %d %d", &n_cidades_total, &n_estradas, &n_cidades_rota, &cidade_conserto);
        if (n_cidades_total == 0 && n_estradas == 0 && n_cidades_rota == 0 && cidade_conserto == 0)
            break; // Quando for 4 zeros seguidos, o programa termina.

        int grafo[n_cidades_total][n_cidades_total];

        // A priori, n temos estrada (pedágio).
        // Então definiremos o grafo com um pedágio irreal, mostrando a inexistência da estrada.
        for (int i = 0; i < n_cidades_total; i++)
        {
            for (int j = 0; j < n_cidades_total; j++)
            {
                grafo[i][j] = 99999;
            }
        }

        // Agora vamos ver qual estrada existe mesmo:
        for (int i = 0; i < n_estradas; i++)
        {
            int t1, t2, p;
            scanf("%d%d%d", &t1, &t2, &p);

            // Sentido t1 -> t2
            if (t1 >= n_cidades_rota || t2 == t1 + 1)
            {
                if (p < grafo[t1][t2])
                    grafo[t1][t2] = p;
            }

            // Sentido t2 -> t1
            if (t2 >= n_cidades_rota || t1 == t2 + 1)
            {
                if (p < grafo[t2][t1])
                    grafo[t2][t1] = p;
            }
        }

        int d[n_cidades_total];
        Dijkstra(n_cidades_total, grafo, cidade_conserto, d);

        printf("%d\n", d[n_cidades_rota - 1]);
    }
    return 0;
}
