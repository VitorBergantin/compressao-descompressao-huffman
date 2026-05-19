#ifndef FILAPRIORIDADE
#define FILAPRIORIDADE

typedef struct No {
	char ch;
	int freq;
	struct No *esq;
	struct No *dir;
}No;

typedef struct {
	int fim;
	int qtdAtual;
	int capacidade;
	No **elem;
}FilaPro;

FilaPro* criarFila();

No* criarNo(char ch, int freq);

int filaCheia(FilaPro *fila);

int enfileirar(FilaPro *fila, No *novo);

int filaVazia(FilaPro *fila);

No* desenfileirar(FilaPro *fila);

FilaPro* liberarMemoria(FilaPro *fila);

void liberarArvore(No* raiz);

#endif
