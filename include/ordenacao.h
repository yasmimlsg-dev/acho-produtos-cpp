#ifndef ORDENACAO_H
#define ORDENACAO_H

#include "produto.h"

/*
 * Ordena o vetor de produtos em ordem crescente pelo campo sku utilizando
 * o algoritmo Quick Sort implementado manualmente (com pivô central).
 *
 * Deve ser chamada após carga inicial, inclusão, alteração e antes de
 * gravar os registros no arquivo texto para manter a busca binária válida.
 *
 * Parâmetros:
 *   lista      - vetor de produtos armazenado em memória
 *   quantidade - quantidade atual de registros válidos no vetor
 */
void ordenarProdutos(Produto lista[], int quantidade);

/*
 * Verifica se o vetor de produtos está ordenado crescentemente pelo campo sku.
 *
 * Retorno:
 *   1 - se estiver ordenado (ou possuir 0 ou 1 registro)
 *   0 - se encontrar registros fora de ordem ou se o ponteiro for nulo
 */
int estaOrdenadoPorSku(const Produto lista[], int quantidade);

#endif
