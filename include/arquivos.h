#ifndef ARQUIVOS_H
#define ARQUIVOS_H

#include "produto.h"

// Lê os registros do arquivo texto (retorna a quantidade carregada)
int carregarProdutos(Produto lista[]);

// Grava os registros no arquivo texto (retorna 1 em sucesso e 0 em erro)
int salvarProdutos(const Produto lista[], int quantidade);

#endif
