/*
 * Testes da fila de inclusao (fila.h / fila.c).
 * Nao usa arquivo nenhum.
 */

/* sem isso, compilando com -DNDEBUG os assert não rodam */
#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "../include/fila.h"

static Produto produto(int sku) {
    Produto p;
    memset(&p, 0, sizeof(p));
    p.sku = sku;
    snprintf(p.nome, sizeof(p.nome), "Produto %d", sku);
    return p;
}

// quem entra primeiro sai primeiro, mesmo com SKU maior
static void testarOrdemDeChegada(void) {
    FilaProdutos fila;
    Produto p;

    inicializarFila(&fila);
    assert(filaVazia(&fila));

    assert(enfileirar(&fila, produto(300)));
    assert(enfileirar(&fila, produto(200)));
    assert(enfileirar(&fila, produto(250)));
    assert(fila.tamanho == 3);

    assert(desenfileirar(&fila, &p) && p.sku == 300);
    assert(desenfileirar(&fila, &p) && p.sku == 200);
    assert(desenfileirar(&fila, &p) && p.sku == 250);
    assert(filaVazia(&fila));

    // fila vazia: nao tem o que tirar
    assert(desenfileirar(&fila, &p) == 0);

    printf("[OK] testarOrdemDeChegada\n");
}

static void testarSkuNaFila(void) {
    FilaProdutos fila;

    inicializarFila(&fila);
    enfileirar(&fila, produto(300));
    enfileirar(&fila, produto(200));

    assert(skuNaFila(&fila, 300));
    assert(skuNaFila(&fila, 200));
    assert(!skuNaFila(&fila, 101));

    printf("[OK] testarSkuNaFila\n");
}

// enche a fila, esvazia um pouco e enche de novo:
// o fim tem que dar a volta no vetor sem perder a ordem
static void testarFilaCircular(void) {
    FilaProdutos fila;
    Produto p;
    int i;

    inicializarFila(&fila);

    for (i = 1; i <= MAX_PRODUTOS; i++) {
        assert(enfileirar(&fila, produto(i)));
    }
    assert(filaCheia(&fila));
    assert(enfileirar(&fila, produto(999)) == 0);

    for (i = 1; i <= 30; i++) {
        assert(desenfileirar(&fila, &p) && p.sku == i);
    }

    // estes entram nas posicoes 0..29 do vetor (deu a volta)
    for (i = 101; i <= 130; i++) {
        assert(enfileirar(&fila, produto(i)));
    }
    assert(filaCheia(&fila));
    assert(skuNaFila(&fila, 130));
    assert(!skuNaFila(&fila, 30));

    for (i = 31; i <= 130; i++) {
        assert(desenfileirar(&fila, &p) && p.sku == i);
    }
    assert(filaVazia(&fila));

    printf("[OK] testarFilaCircular\n");
}

int main(void) {
    testarOrdemDeChegada();
    testarSkuNaFila();
    testarFilaCircular();

    printf("Todos os testes da fila passaram com sucesso!\n");
    return 0;
}
