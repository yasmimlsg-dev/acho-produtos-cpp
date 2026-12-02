#ifndef ARQUIVOS_H
#define ARQUIVOS_H

#include <vector>
#include <string>
#include "produto.h"

// Carrega os registros do arquivo .txt para o vetor em memória ao iniciar
std::vector<Produto> carregarProdutos(const std::string& caminhoArquivo);

// Grava o vetor atualizado (e já ordenado) no arquivo .txt
bool salvarProdutos(const std::string& caminhoArquivo, const std::vector<Produto>& produtos);

#endif