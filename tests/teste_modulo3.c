
#include <stdio.h>

#include "../include/produto.h"
#include "../include/arquivos.h"
#include "../include/ordenacao.h"

int main(void) {
    Produto lista[MAX_PRODUTOS];
    int quantidade;

    // Carrega os produtos já cadastrados.
    quantidade = carregarProdutos(lista);

    // Organiza os produtos pelo SKU.
    ordenarProdutos(lista, quantidade);

    printf("Produtos carregados: %d\n", quantidade);

    // Executa o cadastro.
    cadastrar_produto(lista, &quantidade);

    // Consulta produtos pelo SKU
    consultar_produto(lista, quantidade);

    // Exibe a quantidade atual.
    printf("\nTotal de produtos: %d\n", quantidade);

    return 0;
}
