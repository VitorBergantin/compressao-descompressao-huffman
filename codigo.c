#include <stdio.h>
#include <stdlib.h>
#include "meustipos.h"
#include "codigo.h"

boolean novo_codigo (Codigo* c) {
	c->byte = (U8*)malloc(sizeof(U8));
	if (c->byte==NULL) return false;
	
	c->byte[0]=0;
    c->capacidade=8;
    c->tamanho=0;
    return true;
}

void free_codigo (Codigo* c) {
	if (c->byte != NULL) 
		free(c->byte);
	c->byte = NULL;
}

boolean adiciona_bit(Codigo* c, U8 valor) {

    if (c->tamanho == c->capacidade) {
        int novoBytes = (c->capacidade / 8) + 1;

        U8* novo = malloc(novoBytes * sizeof(U8));
        if (!novo) return false;

        int i;
        for (i = 0; i < c->capacidade / 8; i++)
            novo[i] = c->byte[i];

        novo[c->capacidade / 8] = 0;

        free(c->byte);
        c->byte = novo;

        c->capacidade += 8;
    }

    int byteIndex = c->tamanho / 8;
    int bitIndex = 7 - (c->tamanho % 8);

    if (valor == 1)
        c->byte[byteIndex] |= (1 << bitIndex);   // (00000000) OU (00000100) = (00000100), quando bitIndex = 5
    else
        c->byte[byteIndex] &= ~(1 << bitIndex);  // (01110*0*00) E (01110*1*00) = (01110*0*00), quando bitIndex = 5

    c->tamanho++;

    return true;
}

boolean joga_fora_bit (Codigo* c /* por referência */)
{
    if (c->tamanho==0) return false;

    c->byte[c->capacidade/8-1]>>=1;
    c->tamanho--;

    if (c->capacidade>8 && c->capacidade-c->tamanho==8)
    {
        U8* novo=(U8*)malloc((c->capacidade/8-1)*sizeof(U8));
        if (novo==NULL) return false;
		
		int i;
        for(i=0;i<c->tamanho/8;i++)
            novo[i]=c->byte[i];

        free(c->byte);
        c->byte=novo;

        c->capacidade-=8;
    }
    
    return true;
}

boolean pega_byte (Codigo c /* por valor "*/, U8 qual, U8* b /*por referencia */)
{
	if (qual>c.capacidade/8) return false;
	
	*b=c.byte[qual];
	return true;
}

boolean clone (Codigo original, /* por valor */ Codigo* copia    /* por referencia */)
{
    copia->byte=(U8*)malloc(original.capacidade/8*sizeof(U8));
    if (copia->byte==NULL) return false;

	int i;
    for(i=0;i<original.capacidade/8;i++)
        copia->byte[i]=original.byte[i];

    copia->capacidade=original.capacidade;
    copia->tamanho=original.tamanho;
    return true;
}


