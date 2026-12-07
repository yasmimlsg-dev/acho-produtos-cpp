#ifndef PRODUTO_H
#define PRODUTO_H

#define MAX_PRODUTOS 100
#define TAM_NOME 100
#define TAM_CATEGORIA 50

typedef struct {
    int sku;
    char nome[TAM_NOME];
    char categoria[TAM_CATEGORIA];
    double precoBase;
    double desconto;
    int estoque;
} Produto;

void cadastrar_produto(Produto lista[], int *quantidade);
void consultar_produto(const Produto lista[], int quantidade);

// Módulo 5: lista todos os produtos em formato de tabela, na ordem do vetor
// (que deve estar ordenado pelo SKU), com o preço final calculado (RF10).
void listar_produtos(const Produto lista[], int quantidade);

// Base da função para aplicar desconto no valorFinal sem alterar o valorBase
double calcularPrecoFinal(double precoBase, double desconto);

#endif
