#include <stddef.h>

#include "../include/ordenacao.h"

/*
 * Troca integralmente dois registros do tipo Produto em memória,
 * preservando todos os campos (sku, nome, categoria, precoBase, desconto e estoque).
 */
static void trocarProdutos(Produto *a, Produto *b) {
    Produto temp = *a;
    *a = *b;
    *b = temp;
}

/*
 * Particiona o subvetor lista[inicio..fim] em torno de um pivô.
 *
 * Escolha do pivô central: evita o pior caso O(n^2) quando o vetor já está
 * ordenado ou quase ordenado (situação comum após inclusões, alterações
 * e antes da gravação no arquivo .txt), mantendo complexidade média O(n log n).
 */
static int particionar(Produto lista[], int inicio, int fim) {
    int meio = inicio + (fim - inicio) / 2;

    /* Move o pivô central para o final para aplicar o particionamento de Lomuto. */
    if (meio != fim) {
        trocarProdutos(&lista[meio], &lista[fim]);
    }

    int pivoSku = lista[fim].sku;
    int i = inicio - 1;

    for (int j = inicio; j < fim; j++) {
        if (lista[j].sku <= pivoSku) {
            i++;
            if (i != j) {
                trocarProdutos(&lista[i], &lista[j]);
            }
        }
    }

    /* Posiciona o pivô em seu lugar definitivo entre menores/iguais e maiores. */
    if (i + 1 != fim) {
        trocarProdutos(&lista[i + 1], &lista[fim]);
    }

    return i + 1;
}

/*
 * Executa recursivamente o Quick Sort sobre o intervalo [inicio..fim].
 */
static void quickSortProdutos(Produto lista[], int inicio, int fim) {
    if (inicio < fim) {
        int indicePivo = particionar(lista, inicio, fim);
        quickSortProdutos(lista, inicio, indicePivo - 1);
        quickSortProdutos(lista, indicePivo + 1, fim);
    }
}

void ordenarProdutos(Produto lista[], int quantidade) {
    if (lista == NULL || quantidade <= 1) {
        return;
    }

    quickSortProdutos(lista, 0, quantidade - 1);
}

int estaOrdenadoPorSku(const Produto lista[], int quantidade) {
    if (quantidade <= 0) {
        return 1;
    }

    if (lista == NULL) {
        return 0;
    }

    for (int i = 0; i < quantidade - 1; i++) {
        if (lista[i].sku > lista[i + 1].sku) {
            return 0;
        }
    }

    return 1;
}
