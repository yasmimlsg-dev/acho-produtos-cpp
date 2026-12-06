#ifndef ARQUIVOS_H
#define ARQUIVOS_H

#include "produto.h"

// Lê os registros
int carregarProdutos(Produto lista[]);

// Gravas os registros
int salvarProdutos(const Produto lista[], int quantidade);

#endif
