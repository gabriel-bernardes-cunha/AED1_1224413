/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Gabriel Bernardes Cunha
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1557
Data        : 01/12/2026
Objetivo    : Realizar uma matriz de potencias de 2
Dificuldade : evitar o "presentation error
Uso de IA   : bugs de sintaxe, imprimir com largura variável
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

int pot(int n, int m)
{
    if (m == 0)
        return 1;
    else
        return n * pot(n, m - 1);
}

int **fmatriz(int n)
{
    int **matriz = (int **)malloc(n * sizeof(int *));

    for (int i = 0; i < n; i++)
        matriz[i] = (int *)malloc(n * sizeof(int));

    return matriz;
}

void liberar(int **matriz, int n)
{
    for (int i = 0; i < n; i++)
        free(matriz[i]);
    free(matriz);
}

int main()
{
    int n;
    while (1)
    {
        scanf("%d", &n);
        if (n == 0)
            break;

        int **matriz = fmatriz(n);

        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
                matriz[i][j] = pot(2, i + j);
        }

        // Preciso ver a largura porque o beecrowd gosta de drenar a paciência
        int maior = pot(2, 2 * n - 2); // perceba: 2n -2 é a maior potencia.
        int l = 1;

        while (maior >= 10)
        {
            maior = maior / 10;
            l++;
        }

        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                if (j == 0)
                    printf("%*d", l, matriz[i][j]);
                else
                    printf(" %*d", l, matriz[i][j]);
            }
            printf("\n");
        }
        printf("\n");

        liberar(matriz, n);
    }

    return 0;
}
