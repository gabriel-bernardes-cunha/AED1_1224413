/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Gabriel Bernardes Cunha
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1548
Data        : 07/12/2026
Objetivo    : Ordenar elementos e ver quantos não mudaram de posição
Dificuldade : Entender a comparação entre ordem de chegada e ordem decrescente e como ver quais não mudaram de posição.
Uso de IA   : Entender como manipularia os vetores.
-------------------------------------------------------------------------- */
#include <stdio.h>

void selection_sort(int v[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int maior = i;
        for (int j = i + 1; j < n; j++) {
            if (v[j] > v[maior]) {
                maior = j;
            }
        }
        if (maior != i) {
            int temp = v[i];
            v[i] = v[maior];
            v[maior] = temp;
        }
    }
}

int main(void) {
    int n;
    scanf("%d", &n);

    while (n > 0) {
        int m;
        scanf("%d", &m);

        int chegada[1001];
        int ordenada[1001];

        for (int i = 0; i < m; i++) {
            scanf("%d", &chegada[i]);
            ordenada[i] = chegada[i];
        }

        selection_sort(ordenada, m);

        int iguais = 0;
        for (int i = 0; i < m; i++) {
            if (chegada[i] == ordenada[i]) {
                iguais++;
            }
        }

        printf("%d\n", iguais);
        n--;
    }

    return 0;
}
