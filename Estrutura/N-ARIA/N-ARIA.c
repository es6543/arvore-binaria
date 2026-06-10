
#include <stdio.h>
#include <stdlib.h>
#include "N-ARIA.h"


PONT buscarChave(PONT raiz, TIPOCHAVE ch) {
    if (raiz == NULL) return NULL;
    if (raiz->chave == ch) return raiz; 
    PONT aux = buscarChave(raiz->ultimoFilho, ch); 
    if (aux) return aux;
    return buscarChave(raiz->proximoIrmao, ch);
}


int numeroDeNos(PONT raiz) {
    if (!raiz) return 0;
    int res = 1;
    PONT filhos = raiz->ultimoFilho;
    while (filhos != NULL) {
        res += numeroDeNos(filhos);
        filhos = filhos->proximoIrmao;
    }
    return res;
}

// retorna o tamanho (numero de nos da arvore)
int numeroDeNos2(PONT raiz) {
    if (!raiz) return 0;
    return 1 + numeroDeNos2(raiz->ultimoFilho) + numeroDeNos2(raiz->proximoIrmao); 
}

// retorna a altura da arvore
int altura(PONT raiz) {
    if (!raiz) return -1;
    int max = -1;
    int temp;
    PONT filhos = raiz->ultimoFilho;
    while (filhos != NULL) {
        temp = altura(filhos);
        if (temp > max) max = temp;
        filhos = filhos->proximoIrmao;
    }
    return max + 1;
}

PONT criarNovoNo(TIPOCHAVE ch) {
    PONT novoNo = (PONT) malloc(sizeof (NO));
    novoNo->ultimoFilho = NULL; 
    novoNo->proximoIrmao = NULL;
    novoNo->chave = ch;
    return novoNo;
}

bool inserirFilho(PONT raiz, TIPOCHAVE novaChave, TIPOCHAVE chavePai) {
    PONT pai = buscarChave(raiz, chavePai);
    if (!pai) return false;
    
    PONT novo = criarNovoNo(novaChave);
    
    
    if (pai->ultimoFilho == NULL) {
        pai->ultimoFilho = novo;
    } else {
        
        PONT atual = pai->ultimoFilho;
        while (atual->proximoIrmao != NULL) {
            atual = atual->proximoIrmao;
        }
        
        atual->proximoIrmao = novo;
    }
    
    return true;
}


void exibirArvore(PONT raiz) {
    if (raiz == NULL) return;
    printf("%d", raiz->chave);
    printf("(");                        
    PONT filhos = raiz->ultimoFilho;
    while (filhos != NULL) {
        exibirArvore(filhos);
        filhos = filhos->proximoIrmao;
    }
    printf(")");                        
}

PONT criarRaiz(TIPOCHAVE novaChave) {
    return criarNovoNo(novaChave);
}




bool removerNo(PONT raiz, TIPOCHAVE ch) {
    if (raiz == NULL) return false;

    PONT anterior = NULL;
    PONT alvo = raiz->ultimoFilho;

    
    while (alvo != NULL && alvo->chave != ch) {
        anterior = alvo;
        alvo = alvo->proximoIrmao;
    }

    
    if (alvo != NULL) {

        
        if (anterior == NULL) {
            raiz->ultimoFilho = alvo->proximoIrmao;
        } else {
            anterior->proximoIrmao = alvo->proximoIrmao;
        }
        
        if (alvo->ultimoFilho != NULL) {
            
            PONT ultimoDaLista = alvo->ultimoFilho;
            
            while (ultimoDaLista->proximoIrmao != NULL) {
                ultimoDaLista = ultimoDaLista->proximoIrmao;
            }

            ultimoDaLista->proximoIrmao = raiz->ultimoFilho;
            raiz->ultimoFilho = alvo->ultimoFilho;
        }

        free(alvo);
        return true;
    }

    
    PONT filho = raiz->ultimoFilho;
    
    while (filho != NULL) {
        if (removerNo(filho, ch)) return true;
        filho = filho->proximoIrmao;
    }

    return false;
}