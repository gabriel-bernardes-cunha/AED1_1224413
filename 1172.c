/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Gabriel Bernardes Cunha
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1172
Data        : 01/12/2026
Objetivo    : Ler em um vetor e descrevê-lo. Tudo usando ponteiros
Dificuldade : Como fazer plenamente em ponteiros
Uso de IA   : Para verificar como um vetor seria em ponteiros.
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int *p = (int *)malloc(10 * sizeof(int));

    for (int i = 0; i < 10; i++)
    {
        scanf("%d", p + i);
        if (*(p + i) <= 0)
            *(p + i) = 1;
    }
    for (int i = 0; i < 10; i++)
    {
        printf("X[%d] = %d\n", i, *(p + i));
    }
    free(p);
    return 0;
}
