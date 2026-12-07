/* sem isso, compilando com -DNDEBUG os assert não rodam */
#undef NDEBUG
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "../include/produto.h"
#include "../include/arquivos.h"
#include "../include/ordenacao.h"
#include "../include/busca.h"

#define CAMINHO_DADOS "dados/produtos.txt"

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

static void verificarProdutoIgual(const Produto *a, const Produto *b) {
    assert(a->sku == b->sku);
    assert(strcmp(a->nome, b->nome) == 0);
    assert(strcmp(a->categoria, b->categoria) == 0);
    assert(fabs(a->precoBase - b->precoBase) < 1e-6);
    assert(fabs(a->desconto - b->desconto) < 1e-6);
    assert(a->estoque == b->estoque);
}

static void testarCalculoPrecoFinal(void) {
    assert(fabs(calcularPrecoFinal(200.0, 10.0) - 180.0) < 1e-6);
    assert(fabs(calcularPrecoFinal(150.0, 0.0) - 150.0) < 1e-6);
    assert(fabs(calcularPrecoFinal(100.0, 100.0) - 0.0) < 1e-6);

    /* Proteção para valores fora da faixa esperada */
    assert(fabs(calcularPrecoFinal(100.0, -15.0) - 100.0) < 1e-6);
    assert(fabs(calcularPrecoFinal(100.0, 150.0) - 0.0) < 1e-6);
    assert(fabs(calcularPrecoFinal(-50.0, 10.0) - 0.0) < 1e-6);

    printf("[OK] testarCalculoPrecoFinal\n");
}

static void testarOrdenacaoCasosExtremos(void) {
    Produto unico[1];
    Produto dois[2];

    /* Ponteiro nulo e vetor vazio não devem falhar */
    ordenarProdutos(NULL, 0);
    ordenarProdutos(NULL, 5);
    assert(estaOrdenadoPorSku(NULL, 0) == 1);
    assert(estaOrdenadoPorSku(NULL, 3) == 0);

    unico[0] = criarProduto(50, "Webcam HD", "Informatica", 250.0, 10.0, 12);
    ordenarProdutos(unico, 0);
    ordenarProdutos(unico, -1);
    ordenarProdutos(unico, 1);
    assert(estaOrdenadoPorSku(unico, 1) == 1);
    assert(unico[0].sku == 50);

    /* Dois elementos já ordenados */
    dois[0] = criarProduto(10, "Item A", "Cat A", 10.0, 0.0, 1);
    dois[1] = criarProduto(20, "Item B", "Cat B", 20.0, 5.0, 2);
    assert(estaOrdenadoPorSku(dois, 2) == 1);
    ordenarProdutos(dois, 2);
    assert(estaOrdenadoPorSku(dois, 2) == 1);
    assert(dois[0].sku == 10 && dois[1].sku == 20);

    /* Dois elementos invertidos */
    dois[0] = criarProduto(20, "Item B", "Cat B", 20.0, 5.0, 2);
    dois[1] = criarProduto(10, "Item A", "Cat A", 10.0, 0.0, 1);
    assert(estaOrdenadoPorSku(dois, 2) == 0);
    ordenarProdutos(dois, 2);
    assert(estaOrdenadoPorSku(dois, 2) == 1);
    assert(dois[0].sku == 10 && dois[1].sku == 20);

    printf("[OK] testarOrdenacaoCasosExtremos\n");
}

static void testarOrdenacaoPadroesEIntegridade(void) {
    Produto esperados[6];
    esperados[0] = criarProduto(101, "Fone Bluetooth", "Eletronicos", 200.0, 10.0, 15);
    esperados[1] = criarProduto(105, "Cadeira Gamer", "Moveis", 1200.0, 20.0, 5);
    esperados[2] = criarProduto(210, "Mouse Sem Fio", "Informatica", 120.0, 5.0, 40);
    esperados[3] = criarProduto(350, "Monitor 27", "Eletronicos", 1450.0, 12.5, 7);
    esperados[4] = criarProduto(499, "SSD 1TB", "Armazenamento", 480.0, 15.0, 18);
    esperados[5] = criarProduto(900, "Mesa Escritorio", "Moveis", 790.0, 0.0, 3);

    /* 1. Vetor já ordenado */
    Produto ordenado[6];
    memcpy(ordenado, esperados, sizeof(esperados));
    ordenarProdutos(ordenado, 6);
    assert(estaOrdenadoPorSku(ordenado, 6) == 1);
    for (int i = 0; i < 6; i++) {
        verificarProdutoIgual(&ordenado[i], &esperados[i]);
    }

    /* 2. Vetor inversamente ordenado */
    Produto invertido[6];
    for (int i = 0; i < 6; i++) {
        invertido[i] = esperados[5 - i];
    }
    assert(estaOrdenadoPorSku(invertido, 6) == 0);
    ordenarProdutos(invertido, 6);
    assert(estaOrdenadoPorSku(invertido, 6) == 1);
    for (int i = 0; i < 6; i++) {
        verificarProdutoIgual(&invertido[i], &esperados[i]);
    }

    /* 3. Vetor embaralhado */
    Produto embaralhado[6] = {
        esperados[3], esperados[0], esperados[5],
        esperados[2], esperados[4], esperados[1]
    };
    assert(estaOrdenadoPorSku(embaralhado, 6) == 0);
    ordenarProdutos(embaralhado, 6);
    assert(estaOrdenadoPorSku(embaralhado, 6) == 1);
    for (int i = 0; i < 6; i++) {
        verificarProdutoIgual(&embaralhado[i], &esperados[i]);
    }

    printf("[OK] testarOrdenacaoPadroesEIntegridade\n");
}

static void testarCapacidadeMaximaEBinSearchCompleta(void) {
    Produto lista[MAX_PRODUTOS];

    /* Preenche 100 produtos em ordem não trivial (permutação determinística) */
    for (int i = 0; i < MAX_PRODUTOS; i++) {
        int codigoPermutado = (i * 37 + 13) % MAX_PRODUTOS;
        int sku = (codigoPermutado + 1) * 10;
        char nome[TAM_NOME];
        snprintf(nome, sizeof(nome), "Produto %d", sku);
        lista[i] = criarProduto(sku, nome, "Geral", 50.0 + codigoPermutado, 5.0, i + 1);
    }

    assert(estaOrdenadoPorSku(lista, MAX_PRODUTOS) == 0);
    ordenarProdutos(lista, MAX_PRODUTOS);
    assert(estaOrdenadoPorSku(lista, MAX_PRODUTOS) == 1);

    /* Todos os 100 elementos devem ser localizados na posição exata pela busca binária */
    for (int i = 0; i < MAX_PRODUTOS; i++) {
        int skuEsperado = (i + 1) * 10;
        int idx = buscarProdutoPorSku(lista, MAX_PRODUTOS, skuEsperado);
        assert(idx == i);
        assert(lista[idx].sku == skuEsperado);
        assert(skuExiste(lista, MAX_PRODUTOS, skuEsperado) == 1);
    }

    /* SKUs ausentes não devem ser encontrados */
    assert(buscarProdutoPorSku(lista, MAX_PRODUTOS, 0) == -1);
    assert(buscarProdutoPorSku(lista, MAX_PRODUTOS, 5) == -1);
    assert(buscarProdutoPorSku(lista, MAX_PRODUTOS, 555) == -1);
    assert(buscarProdutoPorSku(lista, MAX_PRODUTOS, 9999) == -1);
    assert(skuExiste(lista, MAX_PRODUTOS, 555) == 0);

    printf("[OK] testarCapacidadeMaximaEBinSearchCompleta\n");
}

static void testarBuscaBinariaCasosExtremos(void) {
    Produto unico[1];
    Produto lista[5];

    /* Nulos e quantidades inválidas */
    assert(buscarProdutoPorSku(NULL, 5, 100) == -1);
    assert(skuExiste(NULL, 5, 100) == 0);

    unico[0] = criarProduto(200, "Unico", "Teste", 100.0, 0.0, 1);
    assert(buscarProdutoPorSku(unico, 0, 200) == -1);
    assert(buscarProdutoPorSku(unico, -3, 200) == -1);
    assert(buscarProdutoPorSku(unico, 1, 200) == 0);
    assert(buscarProdutoPorSku(unico, 1, 100) == -1);
    assert(buscarProdutoPorSku(unico, 1, 300) == -1);

    /* Vetor com 5 elementos ordenados */
    lista[0] = criarProduto(10, "P10", "Cat", 10.0, 0.0, 1);
    lista[1] = criarProduto(30, "P30", "Cat", 30.0, 0.0, 1);
    lista[2] = criarProduto(50, "P50", "Cat", 50.0, 0.0, 1);
    lista[3] = criarProduto(70, "P70", "Cat", 70.0, 0.0, 1);
    lista[4] = criarProduto(90, "P90", "Cat", 90.0, 0.0, 1);

    /* Primeiro, meio e último */
    assert(buscarProdutoPorSku(lista, 5, 10) == 0);
    assert(buscarProdutoPorSku(lista, 5, 50) == 2);
    assert(buscarProdutoPorSku(lista, 5, 90) == 4);

    /* Abaixo do mínimo, entre elementos, acima do máximo e negativo/zero */
    assert(buscarProdutoPorSku(lista, 5, -5) == -1);
    assert(buscarProdutoPorSku(lista, 5, 0) == -1);
    assert(buscarProdutoPorSku(lista, 5, 5) == -1);
    assert(buscarProdutoPorSku(lista, 5, 40) == -1);
    assert(buscarProdutoPorSku(lista, 5, 95) == -1);

    printf("[OK] testarBuscaBinariaCasosExtremos\n");
}

static void testarFluxosCrud(void) {
    Produto lista[MAX_PRODUTOS];
    int quantidade = 3;

    lista[0] = criarProduto(100, "Notebook", "Informatica", 3500.0, 10.0, 4);
    lista[1] = criarProduto(300, "Impressora", "Informatica", 900.0, 5.0, 6);
    lista[2] = criarProduto(500, "Roteador", "Redes", 250.0, 0.0, 12);

    /* Fluxo de inclusão com SKU fora de ordem no final do vetor */
    assert(skuExiste(lista, quantidade, 200) == 0);
    lista[quantidade++] = criarProduto(200, "Hub USB", "Acessorios", 80.0, 0.0, 25);
    ordenarProdutos(lista, quantidade);
    assert(estaOrdenadoPorSku(lista, quantidade) == 1);
    assert(buscarProdutoPorSku(lista, quantidade, 200) == 1);
    assert(buscarProdutoPorSku(lista, quantidade, 300) == 2);
    assert(buscarProdutoPorSku(lista, quantidade, 500) == 3);

    /* Fluxo de alteração de SKU mantendo ordenação */
    int idx = buscarProdutoPorSku(lista, quantidade, 500);
    assert(idx == 3);
    assert(skuExiste(lista, quantidade, 50) == 0);
    lista[idx].sku = 50;
    ordenarProdutos(lista, quantidade);
    assert(estaOrdenadoPorSku(lista, quantidade) == 1);
    assert(buscarProdutoPorSku(lista, quantidade, 50) == 0);
    assert(buscarProdutoPorSku(lista, quantidade, 500) == -1);
    assert(buscarProdutoPorSku(lista, quantidade, 100) == 1);
    assert(buscarProdutoPorSku(lista, quantidade, 200) == 2);
    assert(buscarProdutoPorSku(lista, quantidade, 300) == 3);

    printf("[OK] testarFluxosCrud\n");
}

/*
 * Integração com o Módulo 1. O dados/produtos.txt é só lido, a gravação
 * é testada num arquivo temporário. As chamadas ficam fora do assert
 * porque com -DNDEBUG o assert não executa o que está dentro dele.
 */
#define CAMINHO_TEMPORARIO "tests/tmp_teste_modulo2.txt"

static void testarIntegracaoModulo1EPersistencia(void) {
    Produto lista[MAX_PRODUTOS];
    int quantidade;
    int resultado;

    /* Lê os produtos de demonstração. */
    resultado = definirCaminhoArquivo(CAMINHO_DADOS);
    assert(resultado == 1);
    quantidade = carregarProdutos(lista);
    assert(quantidade == 5);

    resultado = carregarProdutos(NULL);
    assert(resultado == 0);

    ordenarProdutos(lista, quantidade);
    assert(estaOrdenadoPorSku(lista, quantidade) == 1);

    int idx101 = buscarProdutoPorSku(lista, quantidade, 101);
    assert(idx101 == 0);
    assert(strcmp(lista[idx101].nome, "Fone Bluetooth Studio") == 0);
    assert(strcmp(lista[idx101].categoria, "Eletronicos") == 0);
    assert(fabs(calcularPrecoFinal(lista[idx101].precoBase, lista[idx101].desconto) - 180.0) < 1e-6);

    int idx105 = buscarProdutoPorSku(lista, quantidade, 105);
    assert(idx105 == 4);
    assert(strcmp(lista[idx105].nome, "Cadeira Gamer") == 0);
    assert(fabs(calcularPrecoFinal(lista[idx105].precoBase, lista[idx105].desconto) - 960.0) < 1e-6);

    /* Validação de duplicidade e inclusão fora de ordem em memória */
    assert(skuExiste(lista, quantidade, 103) == 1);
    assert(skuExiste(lista, quantidade, 100) == 0);

    lista[quantidade++] = criarProduto(100, "Cabo HDMI", "Acessorios", 40.0, 10.0, 50);
    ordenarProdutos(lista, quantidade);
    assert(estaOrdenadoPorSku(lista, quantidade) == 1);
    assert(buscarProdutoPorSku(lista, quantidade, 100) == 0);
    assert(buscarProdutoPorSku(lista, quantidade, 101) == 1);

    /* Daqui para baixo, tudo é gravado no arquivo temporário. */
    resultado = definirCaminhoArquivo(CAMINHO_TEMPORARIO);
    assert(resultado == 1);

    resultado = salvarProdutos(NULL, 1);
    assert(resultado == 0);
    resultado = salvarProdutos(lista, -1);
    assert(resultado == 0);
    resultado = salvarProdutos(lista, quantidade);
    assert(resultado == 1);

    Produto recarregados[MAX_PRODUTOS];
    int qtdRecarregada = carregarProdutos(recarregados);
    assert(qtdRecarregada == quantidade);
    assert(estaOrdenadoPorSku(recarregados, qtdRecarregada) == 1);
    for (int i = 0; i < quantidade; i++) {
        verificarProdutoIgual(&recarregados[i], &lista[i]);
    }

    remove(CAMINHO_TEMPORARIO);
    definirCaminhoArquivo(NULL);

    printf("[OK] testarIntegracaoModulo1EPersistencia\n");
}

int main(void) {
    testarCalculoPrecoFinal();
    testarOrdenacaoCasosExtremos();
    testarOrdenacaoPadroesEIntegridade();
    testarCapacidadeMaximaEBinSearchCompleta();
    testarBuscaBinariaCasosExtremos();
    testarFluxosCrud();
    testarIntegracaoModulo1EPersistencia();

    printf("Todos os testes do Modulo 2 passaram com sucesso!\n");
    return 0;
}
