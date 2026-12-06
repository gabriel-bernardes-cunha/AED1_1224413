/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Gabriel Bernardes Cunha
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1069
Data        : 05/12/2026
Objetivo    : Contar quantos <> tem em uma expressão
Dificuldade : Só coloquei dois comando erroneamente dentro de laço.
Uso de IA   : Corrigir bugs de sintaxe básicos
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct no
{
    char valor;
    struct no *seg;
} no;

void push(no **head, char n)
{
    no *novo = (no *)malloc(sizeof(no));

    novo->valor = n;
    novo->seg = (*head);
    (*head) = novo;

    return;
}

void pop(no **head)
{
    if ((*head) == NULL)
        return;

    no *atual = (*head);
    (*head) = (*head)->seg;
    free(atual);

    return;
}

void pops(no **head)
{
    if ((*head) == NULL)
        return;

    while ((*head)->seg != NULL)
    {
        no *atual = (*head);
        (*head) = (*head)->seg;
        free(atual);
    }
    no *atual = (*head);
    (*head) = (*head)->seg;
    free(atual);

    return;
}

int main()
{
    int n;
    scanf("%d", &n);

    for (int i = 0; i < n; i++)
    {
        no *head = NULL;
        char exp[1000];
        scanf("%s", exp);
        int l = strlen(exp);

        int k = 0;
        int(*p) = &k;

        for (int j = 0; j < l; j++)
        {
            char atual = exp[j];

            if (atual == '<')
                push(&head, '<');

            else if (head != NULL && atual == '>')
            {
                pop(&head);
                (*p)++;
            }
        }

        pops(&head);

        printf("%d\n", k);
    }
    return 0;
}
