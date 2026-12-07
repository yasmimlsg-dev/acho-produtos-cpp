#ifndef ARQUIVOS_H
#define ARQUIVOS_H

#include "produto.h"

#define CAMINHO_ARQUIVO_PADRAO "dados/produtos.txt"
#define TAM_CAMINHO_ARQUIVO 256

// Muda o arquivo usado (os testes usam um arquivo temporario).
// NULL volta para dados/produtos.txt
int definirCaminhoArquivo(const char *caminho);
const char *obterCaminhoArquivo(void);

// Lê os registros do arquivo texto (retorna a quantidade carregada)
int carregarProdutos(Produto lista[]);

// Mesma coisa, mas conta as linhas que foram ignoradas.
// Se tiver alguma, faz uma copia do arquivo em produtos.txt.bak
int carregarProdutosComRelatorio(Produto lista[], int *linhasIgnoradas, int *copiaCriada);

// Grava os registros no arquivo texto (retorna 1 em sucesso e 0 em erro)
int salvarProdutos(const Produto lista[], int quantidade);

#endif
