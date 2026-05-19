#include <stdio.h>
#include <stdlib.h>
#include "codigo.h"
#include "FilaPro.h"
#include "huffman.h"
#include "descompressao.h"

void descomprimir(unsigned char *dados, int tamanhoBits, No *raiz, FILE *saida) {
    No *atual = raiz;
    int i;

    for (i = 0; i < tamanhoBits; i++) {
        int byteIndex = i / 8;
        int bitIndex = 7 - (i % 8);

        int bit = (dados[byteIndex] >> bitIndex) & 1;   //pega o ultimo bit e desloca para a direita

        if (bit == 0)			//buscando o caractere no código ex: 101 -> E == anda para dir, esq, dir (onde E estará)
            atual = atual->esq;
        else
            atual = atual->dir;

        // chegou em uma folha
        if (atual->esq == NULL && atual->dir == NULL) {
            fputc(atual->ch, saida);
            atual = raiz; 		// volta pra raiz
        }
    }
}

void descompressao() {
	int i;
    char nomeEntrada[100];

    printf("Digite o nome do arquivo .bin: ");
    fgets(nomeEntrada, sizeof(nomeEntrada), stdin);
    nomeEntrada[strcspn(nomeEntrada, "\n")] = '\0';

    if (strstr(nomeEntrada, ".bin") == NULL) {				// valida se termina com ".bin"
        printf("Erro: o arquivo deve ter extensao .bin\n");
        return;
    }

    FILE *in = fopen(nomeEntrada, "rb");
    if (!in) {
        printf("Erro ao abrir arquivo\n");
        return;
    }

    int freq[256];
    fread(freq, sizeof(int), 256, in);

    FilaPro *fila = criarFila();
    for (i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            No *novo = criarNo((unsigned char)i, freq[i]);
            enfileirar(fila, novo);
        }
    }

    No *raiz = arvoreHuffman(fila);

    int tamanhoBits;
    fread(&tamanhoBits, sizeof(int), 1, in);

    int qtdBytes = (tamanhoBits + 7) / 8;
    unsigned char *dados = malloc(qtdBytes);

    fread(dados, sizeof(unsigned char), qtdBytes, in);

    char nomeSaida[100];
    strcpy(nomeSaida, nomeEntrada);

    char *p = strstr(nomeSaida, ".bin");	 //68-74 = o nome de saida recebe o nome de entrada substituindo .bin por .txt
    if (p) {
        strcpy(p, ".txt");
    }

    FILE *out = fopen(nomeSaida, "w");
    if (!out) {
        printf("Erro ao criar arquivo de saída\n");
        fclose(in);
        free(dados);
        return;
    }

    descomprimir(dados, tamanhoBits, raiz, out);

    printf("Arquivo descomprimido salvo como: %s\n", nomeSaida);

    fclose(in);
    fclose(out);
    free(dados);
    liberarArvore(raiz);
}
