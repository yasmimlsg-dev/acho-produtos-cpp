#ifndef BUSCA_H
#define BUSCA_H

#include "produto.h"

/*
 * Realiza a Busca Binária iterativa pelo campo sku sobre o vetor de produtos.
 *
 * Pré-requisito: o vetor deve estar previamente ordenado de forma crescente
 * pelo campo sku (garantido por ordenarProdutos).
 *
 * Parâmetros:
 *   lista      - vetor ordenado de produtos
 *   quantidade - quantidade atual de registros válidos no vetor
 *   sku        - chave primária pesquisada
 *
 * Retorno:
 *   Índice do registro encontrado (0 a quantidade - 1), ou -1 se não existir.
 */
int buscarProdutoPorSku(const Produto lista[], int quantidade, int sku);

/*
 * Verifica se um SKU já está cadastrado no vetor ordenado, utilizando a
 * busca binária para validação de duplicidade (inclusão e alteração).
 *
 * Retorno:
 *   1 - se o SKU já existir no vetor
 *   0 - se o SKU não estiver cadastrado
 */
int skuExiste(const Produto lista[], int quantidade, int sku);

#endif
