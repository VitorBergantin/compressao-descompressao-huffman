#include <stdio.h>
#include <stdlib.h>
#include "FilaPro.h"

No* criarNo(char ch, int freq) {
    No *novo = malloc(sizeof(No));
    if (!novo) return NULL;
    novo->ch = ch;
    novo->freq = freq;
    novo->esq = NULL;
    novo->dir = NULL;
    return novo;
}

FilaPro* criarFila() {
    FilaPro *fila = (FilaPro*) malloc(sizeof(FilaPro));
    if (fila == NULL) {
        printf("Erro ao alocar fila\n");
        return NULL;
    }
	fila->qtdAtual = 0;
	fila->fim = -1;
	fila->capacidade = 256;
	fila->elem = malloc(sizeof(No*) * 256);

    return fila;
}

int filaCheia(FilaPro *fila){
	if (fila->qtdAtual == fila->capacidade)
    	return 1;
	else
    	return 0;
}

int enfileirar(FilaPro *fila, No *novo){
    if (filaCheia(fila)){
        printf("Fila cheia.\n");
        return 0;
    }

    int i = fila->qtdAtual - 1;

    while (i >= 0 && fila->elem[i]->freq > novo->freq) {
        fila->elem[i + 1] = fila->elem[i];
        i--;
    }

    fila->elem[i + 1] = novo;
    fila->qtdAtual++;
    fila->fim = fila->qtdAtual - 1;

    return 1;
}

int filaVazia(FilaPro *fila) {
    if (fila->qtdAtual == 0)
        return 1;
    else
        return 0;
}

No* desenfileirar(FilaPro *fila) {
    if (filaVazia(fila)) {
        printf("Fila vazia.\n");
        return NULL;
    }

    No *removido = fila->elem[0];
    
	int i;
    for (i = 1; i < fila->qtdAtual; i++) {
        fila->elem[i - 1] = fila->elem[i];
    }

    fila->qtdAtual--;
    fila->fim = fila->qtdAtual - 1;

    return removido;
}

FilaPro* liberarMemoria(FilaPro *fila) {
    free(fila->elem);
	free(fila);
    return NULL;
}

void liberarArvore(No* raiz) {
	if (raiz == NULL) return;

	liberarArvore(raiz->esq);
	liberarArvore(raiz->dir);
	free(raiz);
}

