#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "codigo.h"
#include "huffman.h"
#include "FilaPro.h"
#include "meustipos.h"

FILE* lerTexto() {
    char nome[100];

    printf("Digite o nome do arquivo para compressao: ");
    fgets(nome, sizeof(nome), stdin);

    nome[strcspn(nome, "\n")] = '\0';  //troca o final para ser string

    FILE *arquivo = fopen(nome, "r");

    if (arquivo == NULL) {
        printf("Erro ao abrir arquivo\n");
        return NULL;
    }

    return arquivo;
}

No* arvoreHuffman(FilaPro *fila) {
	
	while(fila->qtdAtual>=2) {
		No *ajudante = criarNo('\0', 0);
		
		ajudante->esq = desenfileirar(fila);
		ajudante->dir = desenfileirar(fila);
		
		ajudante->freq = ajudante->esq->freq + ajudante->dir->freq;		//valor somatório de ambos	
		enfileirar(fila, ajudante);
	}
	
	return desenfileirar(fila); 	//arvore pronta
}

void gerarCodigos (No *raiz, char codigo[256], int tamanho, char* codigos[256]) {
	if (raiz == NULL) return;
	
	if (raiz->dir==NULL && raiz->esq==NULL) {  //folha
		codigo[tamanho] = '\0';
		codigos[(unsigned char)raiz->ch] = strdup(codigo);
		return;
	}
	
	//esquerda
	codigo[tamanho] = '0';
    gerarCodigos(raiz->esq, codigo, tamanho + 1, codigos);
	//direita
    codigo[tamanho] = '1';
    gerarCodigos(raiz->dir, codigo, tamanho + 1, codigos);
}

void montaBytes (char* codigos[256], Codigo* bytes, FILE* arquivo) {
	int i;
	int c;
	while ((c=fgetc(arquivo)) != EOF) {
		
		char* codigo = codigos[(unsigned char)c];

		for (i = 0; codigo[i] != '\0'; i++) {
			if (codigo[i] == '1')
				adiciona_bit(bytes, 1);
			else
				adiciona_bit(bytes, 0);
		}
	}	
}

void salvarArquivo (Codigo bytes, int freq[256]) {
	
	char nome[100];
	
	printf("\nDigite o nome do arquivo de saida: ");
    fgets(nome, sizeof(nome), stdin);
    nome[strcspn(nome, "\n")] = '\0';
    
	int len = strlen(nome);

	if (len < 4 || strcmp(nome + len - 4, ".bin") != 0) {
    	strcat(nome, ".bin");
	}
    
	FILE *out = fopen(nome, "wb");
	if (!out) {
		printf("Erro ao criar arquivo!\n");
		return;
	}
	
	fwrite(freq, sizeof(int), 256, out);  //escrevendo os valores da tabela de frequencias
	
	fwrite(&bytes.tamanho, sizeof(bytes.tamanho), 1, out); //escrevendo o tamanho (quantos bits) tem o documento
	
	int qtdBytes = (bytes.tamanho + 7) / 8; //+7 para não perder um possivel byte incompleto
	
	fwrite(bytes.byte, sizeof(bytes.byte[0]), qtdBytes, out);  //escrevendo o texto codificado (em bits)
	
	fclose(out);
	
	printf("\nArquivo salvo como: %s\n", nome);
}

void compressao() {

    int freq[256] = {0};
    int i;

    FILE *arquivo = lerTexto();
    if (arquivo == NULL)
        return;

    int ch;
    while ((ch = fgetc(arquivo)) != EOF) {
        freq[(unsigned char)ch]++;
    }

    rewind(arquivo);

    FilaPro* fila = criarFila();

    for (i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            No *novo = criarNo((unsigned char)i, freq[i]); 	//transformando texto[i] em ascii (valor de cada letra), é possivel contar
															//quantas vezes se repetem cada uma. Ex: A = 65; '65'++ -> apareceu A
            enfileirar(fila, novo);
        }
    }

    if (filaVazia(fila)) {
        printf("Erro ao montar fila\n");
        fclose(arquivo);
        return;
    }

    No* raiz = arvoreHuffman(fila);

    char codigo[256];
    char* codigos[256] = {0};

    gerarCodigos(raiz, codigo, 0, codigos);

    Codigo bytes;
	novo_codigo(&bytes);

    montaBytes(codigos, &bytes, arquivo);

    salvarArquivo(bytes, freq);

    fclose(arquivo);
    
    //limpando espaços alocados
    for (i = 0; i < 256; i++) {
    	if (codigos[i] != NULL)
        	free(codigos[i]);
	}
	
	liberarArvore(raiz);
	free_codigo(&bytes);
}
