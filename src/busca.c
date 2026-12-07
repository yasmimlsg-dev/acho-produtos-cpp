#include <stddef.h>

#include "../include/busca.h"

/*
 * Busca Binária iterativa sobre o vetor previamente ordenado por sku.
 *
 * A cada iteração, calcula o ponto médio evitando overflow (inicio + (fim - inicio) / 2)
 * e descarta metade do espaço de busca, resultando em complexidade O(log n).
 */
int buscarProdutoPorSku(const Produto lista[], int quantidade, int sku) {
    if (lista == NULL || quantidade <= 0) {
        return -1;
    }

    int inicio = 0;
    int fim = quantidade - 1;

    while (inicio <= fim) {
        int meio = inicio + (fim - inicio) / 2;

        if (lista[meio].sku == sku) {
            return meio;
        }

        if (lista[meio].sku < sku) {
            inicio = meio + 1;
        } else {
            fim = meio - 1;
        }
    }

    return -1;
}

int skuExiste(const Produto lista[], int quantidade, int sku) {
    return buscarProdutoPorSku(lista, quantidade, sku) != -1 ? 1 : 0;
}
