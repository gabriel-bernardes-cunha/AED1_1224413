/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Gabriel Bernardes Cunha
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1201
Data        : 04/12/2026
Objetivo    : Realizar operações em árvore binária de busca
Dificuldade : Consertar a função remover raiz
Uso de IA   : Consertar a função remover raiz e entender o porque a minha função estava errada ()
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct no
{
    int valor;
    struct no *esq;
    struct no *dir;
} no;

void existe(no *raiz, int numero)
{
    if (raiz == NULL)
    {
        printf("%d nao existe\n", numero);
        return;
    }

    no *atual = raiz;

    while (atual != NULL && atual->valor != numero) // Primeiro veja NULL
    {
        if (atual->valor > numero)
        {
            atual = atual->esq;
        }
        else
        {
            atual = atual->dir;
        }
    }

    if (atual == NULL)
        printf("%d nao existe\n", numero);
    else
        printf("%d existe\n", numero);
    return;
}

no *insere_galho(no *raiz, int n)
{
    no *novo = (no *)malloc(sizeof(no));
    novo->valor = n;
    novo->esq = NULL;
    novo->dir = NULL;

    if (raiz == NULL)
        return novo;

    no *atual = raiz;
    no *anterior = NULL;

    while (atual != NULL)
    {
        anterior = atual;

        if (atual->valor > novo->valor)
            atual = atual->esq;
        else
            atual = atual->dir;
    }

    if (anterior->valor > novo->valor)
        anterior->esq = novo;
    else
        anterior->dir = novo;

    return raiz;
}

no *RemoveRaiz(no *raiz)
{
    // Caso 0 ou 1 filho: basta subir quem existe (esq ou dir, ou NULL)
    if (raiz->esq == NULL)
    {
        no *temp = raiz->dir;
        free(raiz);
        return temp;
    }
    if (raiz->dir == NULL)
    {
        no *temp = raiz->esq;
        free(raiz);
        return temp;
    }

    // Caso 2 filhos: acha o maior da subárvore esquerda (antecessor)
    no *pai = raiz;
    no *filho = raiz->esq;

    while (filho->dir != NULL)
    {
        pai = filho;
        filho = filho->dir;
    }

    // Copia o valor do antecessor para a raiz
    raiz->valor = filho->valor;

    // Remove o nó 'filho' (que não tem filho direito)
    if (pai == raiz)
        pai->esq = filho->esq;
    else
        pai->dir = filho->esq;

    free(filho);
    return raiz;
}

no *remover_galho(no *raiz, int numero)
{
    if (raiz == NULL)
        return raiz;

    no *atual = raiz;
    no *anterior = NULL;

    while (atual != NULL && atual->valor != numero)
    {
        anterior = atual;

        if (atual->valor > numero)
            atual = atual->esq;
        else
            atual = atual->dir;
    }

    if (atual == NULL) // O valor não existe, não há como o remover.
        return raiz;

    if (anterior == NULL) // O nó encontrado é a raiz da árvore
        return RemoveRaiz(atual);

    else // Achamos, vamos remover:
    {
        if (anterior->esq == atual)
            anterior->esq = RemoveRaiz(atual);

        else
            anterior->dir = RemoveRaiz(atual);
    }
    return raiz;
}

void in(no *raiz, int *primeiro)
{
    if (raiz == NULL)
        return;

    // Percorre toda a sub-árvore esquerda
    in(raiz->esq, primeiro);

    // Imprime a raiz
    if (*primeiro)
    {
        printf("%d", raiz->valor);
        *primeiro = 0;
    }
    else
    {
        printf(" %d", raiz->valor);
    }

    // Percorre toda a sub-árvore direita
    in(raiz->dir, primeiro);
}

void pre(no *raiz, int *primeiro)
{
    if (raiz == NULL)
        return;

    // Imprime a raiz primeiro
    if (*primeiro)
    {
        printf("%d", raiz->valor);
        *primeiro = 0;
    }
    else
    {
        printf(" %d", raiz->valor);
    }

    // Percorre toda a sub-árvore esquerda
    pre(raiz->esq, primeiro);

    // Percorre toda a sub-árvore direita
    pre(raiz->dir, primeiro);
}

void pos(no *raiz, int *primeiro)
{
    if (raiz == NULL)
        return;

    // Percorre toda a sub-árvore esquerda
    pos(raiz->esq, primeiro);

    // Percorre toda a sub-árvore direita
    pos(raiz->dir, primeiro);

    // Imprime a raiz
    if (*primeiro)
    {
        printf("%d", raiz->valor);
        *primeiro = 0;
    }
    else
    {
        printf(" %d", raiz->valor);
    }
}

void libera(no *raiz)
{
    if (raiz == NULL)
        return;
    libera(raiz->esq);
    libera(raiz->dir);
    free(raiz);
}

int main()
{
    char comando[20];
    no *raiz = NULL;

    while (scanf("%s", comando) != EOF)
    {
        int primeiro = 1; // Não posso delcarar dentro de if/else!!

        if (strlen(comando) == 1)
        {

            int numero;
            scanf("%d", &numero);

            if (comando[0] == 'I')
                raiz = insere_galho(raiz, numero);

            else if (comando[0] == 'P')
                existe(raiz, numero);

            else
                raiz = remover_galho(raiz, numero);
        }

        else if (strcmp(comando, "PREFIXA") == 0)
            pre(raiz, &primeiro);

        else if (strcmp(comando, "POSFIXA") == 0)
            pos(raiz, &primeiro);

        else if (strcmp(comando, "INFIXA") == 0)
            in(raiz, &primeiro);

        if (strlen(comando) != 1)
            printf("\n");
    }

    libera(raiz);

    return 0;
}
