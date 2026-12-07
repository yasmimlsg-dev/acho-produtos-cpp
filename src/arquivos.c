#include <stdio.h>

#include "../include/arquivos.h"

#define CAMINHO_ARQUIVO "dados/produtos.txt"

int carregarProdutos(Produto lista[]) {
    FILE *arquivo;
    char linha[300];
    int quantidade = 0;

    if (lista == NULL) {
        return 0;
    }

    arquivo = fopen(CAMINHO_ARQUIVO, "r");

    // Se o arquivo não existir, inicia vazio.
    if (arquivo == NULL) {
        return 0;
    }

    while (fgets(linha, sizeof(linha), arquivo) != NULL
           && quantidade < MAX_PRODUTOS) {

        int resultado = sscanf(
            linha,
            "%d;%99[^;];%49[^;];%lf;%lf;%d",
            &lista[quantidade].sku,
            lista[quantidade].nome,
            lista[quantidade].categoria,
            &lista[quantidade].precoBase,
            &lista[quantidade].desconto,
            &lista[quantidade].estoque
        );

        // Somente adiciona linhas com os seis campos e SKU positivo (RN01).
        if (resultado == 6 && lista[quantidade].sku > 0) {
            quantidade++;
        }
    }

    fclose(arquivo);

    return quantidade;
}

int salvarProdutos(const Produto lista[], int quantidade) {
    if (quantidade < 0 || (quantidade > 0 && lista == NULL)) {
        return 0;
    }

    FILE *arquivo = fopen(CAMINHO_ARQUIVO, "w");
    if (arquivo == NULL) {
        return 0;
    }

    for (int i = 0; i < quantidade; i++) {
        int escrito = fprintf(
            arquivo,
            "%d;%s;%s;%.2f;%.2f;%d\n",
            lista[i].sku,
            lista[i].nome,
            lista[i].categoria,
            lista[i].precoBase,
            lista[i].desconto,
            lista[i].estoque
        );

        if (escrito < 0) {
            fclose(arquivo);
            return 0;
        }
    }

    if (fclose(arquivo) != 0) {
        return 0;
    }

    return 1;
}
