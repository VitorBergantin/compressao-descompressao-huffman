#ifndef HUFFMAN
#define HUFFMAN
#include "FilaPro.h"
#include "codigo.h"

FILE* lerTexto();

No* arvoreHuffman(FilaPro *fila);

void gerarCodigos (No *raiz, char codigo[256], int tamanho, char* codigos[256]);

void montaBytes (char* codigos[256], Codigo* bytes, FILE* arquivo);

void salvarArquivo (Codigo bytes, int freq[256]);

void compressao();

#endif
