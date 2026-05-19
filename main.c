#include <stdio.h>
#include "huffman.h"
#include "descompressao.h"

int main() {
    int opcao, valido = 0;
    
	printf("Bem vindo ao programa que comprime e descomprime arquivos!\n");
	
	while (valido == 0) {
		printf("O que deseja fazer com seu arquivo? \n\n");
    	printf("1 - Comprimir\n2 - Descomprimir\n\n");
    	scanf("%d", &opcao);
    	getchar(); 												//apenas para limpar o buffer (corrigindo erro)
    
    	if (opcao != 1 && opcao != 2) {
    		printf("Opcao invalida! Tente novamente!\n");
		} else {
			if (opcao == 1) {
	    		valido = 1;
	    		compressao();
	    	} else {
	    		valido = 1;
	        	descompressao();
	    	}
		}
	}
    return 0;
}
