#include <stdio.h>
#include <stdlib.h>
#include "avl.h"


int altura(No *n) {
    return (n == NULL) ? 0 : n->altura;
}

static int maximo(int a, int b) {
    return (a > b) ? a : b;
}

int fatorBalanceamento(No *n) {
    if (n == NULL) return 0;
    return altura(n->esq) - altura(n->dir);
}

static void atualizarAltura(No *n) {
    if (n != NULL)
        n->altura = 1 + maximo(altura(n->esq), altura(n->dir));
}


No *rotacaoDireita(No *y) {
    No *x  = y->esq;
    No *T2 = x->dir;

    
    x->dir = y;
    y->esq = T2;

    
    atualizarAltura(y);
    atualizarAltura(x);

    return x; 
}


No *rotacaoEsquerda(No *x) {
    No *y  = x->dir;
    No *T2 = y->esq;

    
    y->esq = x;
    x->dir = T2;

    
    atualizarAltura(x);
    atualizarAltura(y);

    return y; 
}



static No *rebalancear(No *n) {
    if (n == NULL) return NULL;

    atualizarAltura(n);
    int fb = fatorBalanceamento(n);

    
    if (fb > 1 && fatorBalanceamento(n->esq) >= 0)
        return rotacaoDireita(n);

    
    if (fb > 1 && fatorBalanceamento(n->esq) < 0) {
        n->esq = rotacaoEsquerda(n->esq);   
        return rotacaoDireita(n);
    }

    
    if (fb < -1 && fatorBalanceamento(n->dir) <= 0)
        return rotacaoEsquerda(n);

    
    if (fb < -1 && fatorBalanceamento(n->dir) > 0) {
        n->dir = rotacaoDireita(n->dir);    
        return rotacaoEsquerda(n);
    }

    return n; 
}



No *criarNo(int chave) {
    No *novo = (No *)malloc(sizeof(No));
    if (novo == NULL) {
        fprintf(stderr, "Erro: falha na alocação de memória.\n");
        exit(EXIT_FAILURE);
    }
    novo->chave  = chave;
    novo->esq    = NULL;
    novo->dir    = NULL;
    novo->altura = 1;
    return novo;
}



No *inserir(No *raiz, int chave) {
    
    if (raiz == NULL)
        return criarNo(chave);

    if (chave < raiz->chave)
        raiz->esq = inserir(raiz->esq, chave);
    else if (chave > raiz->chave)
        raiz->dir = inserir(raiz->dir, chave);
    else {
        printf("  [AVL] Aviso: chave %d já existe. Operação ignorada.\n", chave);
        return raiz;
    }

   
    return rebalancear(raiz);
}



static No *menorNo(No *n) {
    No *atual = n;
    while (atual->esq != NULL)
        atual = atual->esq;
    return atual;
}


No *remover(No *raiz, int chave) {
    if (raiz == NULL) {
        printf("  [AVL] Aviso: chave %d não encontrada.\n", chave);
        return NULL;
    }

    if (chave < raiz->chave) {
        raiz->esq = remover(raiz->esq, chave);

    } else if (chave > raiz->chave) {
        raiz->dir = remover(raiz->dir, chave);

    } else {
        

        if (raiz->esq == NULL || raiz->dir == NULL) {
            
            No *temp = (raiz->esq != NULL) ? raiz->esq : raiz->dir;
            free(raiz);
            return rebalancear(temp);

        } else {
            No *suc    = menorNo(raiz->dir);
            raiz->chave = suc->chave;
            raiz->dir   = remover(raiz->dir, suc->chave);
        }
    }

    return rebalancear(raiz);
}



No *buscar(No *raiz, int chave) {
    if (raiz == NULL)          return NULL;
    if (chave == raiz->chave)  return raiz;
    if (chave < raiz->chave)   return buscar(raiz->esq, chave);
    return                            buscar(raiz->dir, chave);
}



int contarNos(No *raiz) {
    if (raiz == NULL) return 0;
    return 1 + contarNos(raiz->esq) + contarNos(raiz->dir);
}



void imprimirEmOrdem(No *raiz) {
    if (raiz == NULL) return;
    imprimirEmOrdem(raiz->esq);
    printf("%d ", raiz->chave);
    imprimirEmOrdem(raiz->dir);
}

void imprimirPreOrdem(No *raiz) {
    if (raiz == NULL) return;
    printf("%d ", raiz->chave);
    imprimirPreOrdem(raiz->esq);
    imprimirPreOrdem(raiz->dir);
}

void imprimirPosOrdem(No *raiz) {
    if (raiz == NULL) return;
    imprimirPosOrdem(raiz->esq);
    imprimirPosOrdem(raiz->dir);
    printf("%d ", raiz->chave);
}



void imprimirArvore(No *raiz, int nivel) {
    if (raiz == NULL) return;

    imprimirArvore(raiz->dir, nivel + 1);

    for (int i = 0; i < nivel; i++)
        printf("        ");           /* 8 espaços por nível */

    printf("[%3d | h=%d | fb=%+d]\n",
           raiz->chave,
           raiz->altura,
           fatorBalanceamento(raiz));

    imprimirArvore(raiz->esq, nivel + 1);
}



void liberarArvore(No *raiz) {
    if (raiz == NULL) return;
    liberarArvore(raiz->esq);
    liberarArvore(raiz->dir);
    free(raiz);
}
