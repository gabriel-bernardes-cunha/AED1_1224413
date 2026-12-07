/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Gabriel Bernardes Cunha
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1080
Data        : 25/08/2026
Objetivo    : Realizar o exercício 1080 por alocação dinâmica.
Dificuldade : Não houve
Uso de IA   : Não foi usada
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int *Vetor, Maior, Posicao, n = 100;
    
    Vetor = (int*) malloc (n*sizeof(int));
    
    for (int i = 0; i < n; i++)
    {

        scanf("%d", &Vetor[i]);

        if (i == 0)
        {
            Maior = Vetor[i];
            Posicao = i;
        }

        if (Vetor[i] > Maior)
        {
            Maior = Vetor[i];
            Posicao = i;
        }
    }
    printf("%d\n%d\n", Maior, Posicao + 1);

    free(Vetor);
    
    return 0;
}
