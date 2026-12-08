/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Gabriel Bernardes Cunha
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1025
Data        : 06/12/2026
Objetivo    : Ordenar os valores dos mármores e ver os valores na primeira posição
Dificuldade : Entender o problema e usar quicksort
Uso de IA   : Entender o problema e usar quicksort
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

int Separa(int p, int r, int v[]) {
    int c, j, k, t;
    c = v[r];
    j = p;
    for (k = p; k < r; k++) {
        if (v[k] <= c) {
            t = v[j];
            v[j] = v[k];
            v[k] = t;
            j++;
        }
    }
    v[r] = v[j];
    v[j] = c;
    return j;
}

void Quicksort(int p, int r, int v[]) {
    int j;
    if (p < r) {
        j = Separa(p, r, v);
        Quicksort(p, j - 1, v);
        Quicksort(j + 1, r, v);
    }
}

int busca(int x, int n, int v[]) 
{
    int fundo = -1;
    int teto = n;
    int m;

    while (fundo < teto - 1) 
    {
        m = (fundo + teto) / 2;
        if (v[m] < x) 
        {
            fundo = m;
        } 
        else {
            teto = m;
        }
    }

    return teto;
}

int main(void) {
    int n, q;
    int caso = 1;
    int v[100005];

    while (scanf("%d %d", &n, &q) == 2) {
        if (n == 0 && q == 0)
            break;

        for (int i = 0; i < n; i++)
            scanf("%d", &v[i]);

        if (n > 0) 
            Quicksort(0, n - 1, v);

        printf("CASE# %d:\n", caso);
        caso++;

        for (int i = 0; i < q; i++) {
            int x;
            scanf("%d", &x);

            int pos = busca(x, n, v);
            if (pos < n && v[pos] == x) 
            {
                printf("%d found at %d\n", x, pos + 1);
            } 
            else 
            {
                printf("%d not found\n", x);
            }
        }
    }

    return 0;
}
