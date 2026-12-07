#ifndef FILA_H
#define FILA_H

#include "produto.h"

// Fila de produtos esperando para entrar no catalogo (FIFO:
// o primeiro que entra e o primeiro que sai).
// E uma fila circular: quando o "fim" chega no final do vetor,
// ele volta para a posicao 0 e reaproveita o espaco livre.
typedef struct FilaProdutos {
    Produto itens[MAX_PRODUTOS];
    int inicio;    // posicao do primeiro da fila
    int fim;       // posicao onde entra o proximo
    int tamanho;   // quantos produtos tem na fila
} FilaProdutos;

void inicializarFila(FilaProdutos *fila);
int filaVazia(const FilaProdutos *fila);
int filaCheia(const FilaProdutos *fila);

// Coloca no fim da fila. Retorna 0 se a fila estiver cheia.
int enfileirar(FilaProdutos *fila, Produto produto);

// Tira o primeiro da fila. Retorna 0 se a fila estiver vazia.
int desenfileirar(FilaProdutos *fila, Produto *produto);

// Retorna 1 se algum produto da fila tem esse SKU.
int skuNaFila(const FilaProdutos *fila, int sku);

// Mostra os SKUs na ordem em que vao ser processados.
void mostrarFila(const FilaProdutos *fila);

#endif
