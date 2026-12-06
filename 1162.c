/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Gabriel Bernardes Cunha
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1162
Data        : 05/12/2026
Objetivo    : Quantas trocas mínimas consigo de vagões?
Dificuldade : Entender bubblesort
Uso de IA   : Entender e aplicar bubblesort
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

int bubbleSort(int arr[], int n)
{
    int swaps = 0;
    for (int i = 0; i < n - 1; i++)
    {
        int trocou = 0;

        for (int j = 0; j < n - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                trocou = 1;
                swaps++;
            }
        }

        if (trocou == 0)
        {
            break;
        }
    }
    return swaps;
}

int main()
{
    int n;
    scanf("%d", &n);

    for (int i = 0; i < n; i++)
    {
        int s, L;
        scanf("%d", &L);

        int *vetor = (int *)malloc(L * sizeof(int));

        for (int j = 0; j < L; j++)
            scanf("%d", &vetor[j]);

        s = bubbleSort(vetor, L);

        printf("Optimal train swapping takes %d swaps.\n", s);

        free(vetor);
    }
    return 0;
}
