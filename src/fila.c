#include <stdio.h>

#include "../include/fila.h"

void inicializarFila(FilaProdutos *fila) {
    fila->inicio = 0;
    fila->fim = 0;
    fila->tamanho = 0;
}

int filaVazia(const FilaProdutos *fila) {
    return fila->tamanho == 0;
}

int filaCheia(const FilaProdutos *fila) {
    return fila->tamanho == MAX_PRODUTOS;
}

int enfileirar(FilaProdutos *fila, Produto produto) {
    if (filaCheia(fila)) {
        return 0;
    }

    fila->itens[fila->fim] = produto;

    // o % faz o fim voltar para 0 quando passa do tamanho do vetor
    fila->fim = (fila->fim + 1) % MAX_PRODUTOS;
    fila->tamanho++;

    return 1;
}

int desenfileirar(FilaProdutos *fila, Produto *produto) {
    if (filaVazia(fila)) {
        return 0;
    }

    *produto = fila->itens[fila->inicio];

    fila->inicio = (fila->inicio + 1) % MAX_PRODUTOS;
    fila->tamanho--;

    return 1;
}

int skuNaFila(const FilaProdutos *fila, int sku) {
    // percorre a partir do inicio, dando a volta no vetor se precisar
    for (int i = 0; i < fila->tamanho; i++) {
        int pos = (fila->inicio + i) % MAX_PRODUTOS;

        if (fila->itens[pos].sku == sku) {
            return 1;
        }
    }
    return 0;
}

void mostrarFila(const FilaProdutos *fila) {
    printf("Fila de inclusao (%d): ", fila->tamanho);

    if (filaVazia(fila)) {
        printf("vazia\n");
        return;
    }

    printf("inicio -> ");
    for (int i = 0; i < fila->tamanho; i++) {
        int pos = (fila->inicio + i) % MAX_PRODUTOS;

        printf("[%d] ", fila->itens[pos].sku);
    }
    printf("<- fim\n");
}
