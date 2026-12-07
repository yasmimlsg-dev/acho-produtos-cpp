#include "include/produto.h"
#include "include/arquivos.h"
#include "include/ordenacao.h"
#include "include/busca.h"

int main(void) {
    Produto lista[MAX_PRODUTOS];
    int quantidade;

    quantidade = carregarProdutos(lista);
    ordenarProdutos(lista, quantidade);

    // Aqui é a parte do menu principal, my friends.

    return 0;
}
