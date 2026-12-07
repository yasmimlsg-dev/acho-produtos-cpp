
#include <stdio.h>

#include "../include/produto.h"
#include "../include/arquivos.h"
#include "../include/ordenacao.h"

int main(void) {
    Produto lista[MAX_PRODUTOS];
    int quantidade;
    int opcao;

    quantidade = carregarProdutos(lista);

    ordenarProdutos(lista, quantidade);

    printf("====================================\n");
    printf("       TESTE DO MODULO 4\n");
    printf("====================================\n");
    printf("Produtos carregados: %d\n", quantidade);

    do {
        printf("\n========== MENU DE TESTES ==========\n");
        printf("1 - Atualizar produto\n");
        printf("2 - Remover produto\n");
        printf("0 - Sair\n");
        printf("Escolha: ");

        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                editarProduto(lista, quantidade);
                break;

            case 2:
                removerProduto(lista, &quantidade);
                break;

            case 0:
                printf("\nEncerrando os testes...\n");
                break;

            default:
                printf("\nOpcao invalida!\n");
        }

        ordenarProdutos(lista, quantidade);

        printf("\nQuantidade atual de produtos: %d\n", quantidade);

    } while (opcao != 0);

    return 0;
}
