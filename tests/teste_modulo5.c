/*
 * Testes do Módulo 5 (Interface e Listagem).
 *
 * Mostra a listagem tabular em três situações e confere com assert que os
 * produtos chegam ordenados pelo SKU. Este teste apenas LÊ dados/produtos.txt;
 * nenhum arquivo é alterado.
 */

/* sem isso, compilando com -DNDEBUG os assert não rodam */
#undef NDEBUG
#include <assert.h>
#include <stdio.h>

#include "../include/produto.h"
#include "../include/arquivos.h"
#include "../include/ordenacao.h"

static Produto criarProduto(int sku,
                            const char *nome,
                            const char *categoria,
                            double precoBase,
                            double desconto,
                            int estoque) {
    Produto p;
    p.sku = sku;
    snprintf(p.nome, sizeof(p.nome), "%s", nome);
    snprintf(p.categoria, sizeof(p.categoria), "%s", categoria);
    p.precoBase = precoBase;
    p.desconto = desconto;
    p.estoque = estoque;
    return p;
}

/* Lista vazia (ou ponteiro nulo) deve mostrar o aviso, sem falhar. */
static void testarListagemVazia(void) {
    Produto lista[1];

    listar_produtos(NULL, 0);
    listar_produtos(lista, 0);

    printf("[OK] testarListagemVazia\n");
}

/*
 * Produtos incluídos fora de ordem, com nome maior que a coluna e com
 * acentos: depois de ordenar, a tabela deve sair em ordem crescente de SKU,
 * o nome comprido termina em "..." e as colunas continuam alinhadas.
 */
static void testarListagemOrdenada(void) {
    Produto lista[4];
    int quantidade = 0;

    lista[quantidade++] = criarProduto(305, "Cadeira Gamer", "Moveis", 1200.0, 20.0, 5);
    lista[quantidade++] = criarProduto(101, "Smartwatch Esportivo Avançado Pro Max",
                                       "Acessórios", 499.90, 12.5, 3);
    lista[quantidade++] = criarProduto(250, "Mouse Gamer", "Informatica", 90.0, 0.0, 30);
    lista[quantidade++] = criarProduto(7, "Pão de Queijo", "Alimentação", 12.5, 100.0, 40);

    ordenarProdutos(lista, quantidade);

    assert(estaOrdenadoPorSku(lista, quantidade) == 1);
    assert(lista[0].sku == 7);
    assert(lista[3].sku == 305);

    listar_produtos(lista, quantidade);

    printf("[OK] testarListagemOrdenada\n");
}

/* Lista os produtos reais do arquivo, como faz a opção 5 do menu. */
static void testarListagemDoArquivo(void) {
    Produto lista[MAX_PRODUTOS];
    int quantidade = carregarProdutos(lista);

    ordenarProdutos(lista, quantidade);
    assert(estaOrdenadoPorSku(lista, quantidade) == 1);

    listar_produtos(lista, quantidade);

    printf("[OK] testarListagemDoArquivo (%d produto(s) lido(s) de dados/produtos.txt)\n",
           quantidade);
}

int main(void) {
    testarListagemVazia();
    testarListagemOrdenada();
    testarListagemDoArquivo();

    printf("\nTodos os testes do Modulo 5 passaram com sucesso!\n");
    return 0;
}
