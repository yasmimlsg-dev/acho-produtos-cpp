#include <stdio.h>

#include "../include/arquivos.h"
#include "../include/produto.h"
#include "../include/busca.h"
#include "../include/ordenacao.h"

// Cadastra um novo produto.
void cadastrar_produto(Produto lista[], int *quantidade) {
    Produto novo_produto;
    char confirmacao;

    printf("\n========== CADASTRO DO PRODUTO ==========\n");

    printf("Digite o código SKU do produto ");
    scanf("%d", &novo_produto.sku);

    printf("Digite o nome do produto: ");
    scanf(" %99[^\n]", novo_produto.nome);

    printf("Digite a categoria em que o produto se encontra: ");
    scanf(" %49[^\n]", novo_produto.categoria);

    printf("Digite o preço bruto do produto: R$ ");
    scanf("%lf", &novo_produto.precoBase);

    printf("Digite o percentual de desconto do produto: (%%): ");
    scanf("%lf", &novo_produto.desconto);

    printf("Digite a quantidade disponível do produto: ");
    scanf("%d", &novo_produto.estoque);

    printf("\n========== DADOS DO PRODUTO ==========\n");

    printf("SKU: %d\n", novo_produto.sku);
    printf("Nome: %s\n", novo_produto.nome);
    printf("Categoria: %s\n", novo_produto.categoria);
    printf("Preco base: R$ %.2f\n", novo_produto.precoBase);
    printf("Desconto: %.2f%%\n", novo_produto.desconto);

    printf("Preco final: R$ %.2f\n",
           calcularPrecoFinal(novo_produto.precoBase, novo_produto.desconto));

    printf("Estoque: %d\n", novo_produto.estoque);

    printf("\nDeseja confirmar o cadastro? (S/N): ");
    scanf(" %c", &confirmacao);

    if (confirmacao == 'S' || confirmacao == 's'){
        lista[*quantidade] = novo_produto;
        (*quantidade)++;

        ordenarProdutos(lista, *quantidade);
        salvarProdutos(lista, *quantidade);

        printf("\nProduto cadastrado com sucesso!\n");
    } else{
        printf("\nCadastro cancelado!\n");
    }
}

// Consulta um produto pelo SKU.
void consultar_produto(const Produto lista[], int quantidade) {
    int sku;
    int indice;

    printf("\n========== CONSULTA DE PRODUTO ==========\n");

    printf("Digite o SKU: ");
    scanf("%d", &sku);

    indice = buscarProdutoPorSku(lista, quantidade, sku);

    if (indice == -1) {
        printf("\nProduto nao encontrado!\n");
    } else {
        printf("\n========== DADOS DO PRODUTO ==========\n");

        printf("SKU: %d\n", lista[indice].sku);
        printf("Nome: %s\n", lista[indice].nome);
        printf("Categoria: %s\n", lista[indice].categoria);
        printf("Preco base: R$ %.2f\n", lista[indice].precoBase);
        printf("Desconto: %.2f%%\n", lista[indice].desconto);

        printf("Preco final: R$ %.2f\n",
               calcularPrecoFinal(lista[indice].precoBase, lista[indice].desconto));

        printf("Estoque: %d\n", lista[indice].estoque);
    }
}

// Regras da aplicação do desconto (RN03)
double calcularPrecoFinal(double precoBase, double desconto) {
    // Preço base negativo não é válido: o preço final fica zerado.
    if (precoBase < 0.0) {
        return 0.0;
    }

    // O desconto é um percentual e deve ficar entre 0 e 100.
    if (desconto < 0.0) {
        desconto = 0.0;
    } else if (desconto > 100.0) {
        desconto = 100.0;
    }

    double valorDesconto = precoBase * desconto / 100.0;

    return precoBase - valorDesconto;
}
