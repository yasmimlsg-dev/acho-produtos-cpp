
#include <stdio.h>
#include <string.h>

#include "../include/arquivos.h"

#define CAMINHO_ARQUIVO "dados/produtos.txt"

int carregarProdutos(Produto lista[]) {

    FILE *arquivo;

    char linha[300];

    int quantidade = 0;

    arquivo = fopen(CAMINHO_ARQUIVO, "r");

    // Se o arquivo nao existir, inicia vazio.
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

        // Somente adiciona linhas com os seis campos.
        if (resultado == 6) {
            quantidade++;
        }
    }

    fclose(arquivo);

    return quantidade;
}
