#ifndef PRODUTO_H
#define PRODUTO_H

#define MAX_PRODUTOS 100
#define TAM_NOME 100
#define TAM_CATEGORIA 50
#define PERSISTENCIA_RETORNO_SUCESSO 1
#define TAM_BUFFER_NUMERICO 128
#define NUM_COLUNAS ((int) (sizeof COLUNAS / sizeof COLUNAS[0]))

typedef struct {
    int sku;
    char nome[TAM_NOME];
    char categoria[TAM_CATEGORIA];
    double precoBase;
    double desconto;
    int estoque;
} Produto;

typedef enum {

    EDICAO_ERRO = -2,
    EDICAO_NAO_ENCONTRADO = -1,
    EDICAO_CANCELADA = 0,
    EDICAO_SUCESSO = 1

} StatusEdicao;

typedef enum {

    REMOCAO_ERRO = -2,
    REMOCAO_NAO_ENCONTRADO = -1,
    REMOCAO_CANCELADA = 0,
    REMOCAO_SUCESSO = 1

} StatusRemocao;

enum StatusLeitura {

    LEITURA_ERRO = -2,
    LEITURA_EXCESSO = -1,
    LEITURA_FIM = 0,
    LEITURA_OK = 1
};

typedef enum {
    ESQUERDA,   /* textos (nome, categoria) */
    DIREITA     /* números (SKU, preços, desconto, estoque) */
} Alinhamento;

typedef struct {
    const char *titulo;
    int largura;              /* largura do conteúdo, em caracteres */
    Alinhamento alinhamento;
} Coluna;

// A fila de inclusao fica em fila.h
struct FilaProdutos;

// Modulo 3: os produtos confirmados entram numa fila e depois sao
// processados na ordem de chegada, indo para o catalogo ordenado por SKU.
void cadastrar_produto(Produto lista[], int *quantidade, struct FilaProdutos *fila);
void consultar_produto(const Produto lista[], int quantidade);
int editarProduto(Produto produtos[], int quantidade);
int removerProduto(Produto produtos[], int *quantidade);

// Módulo 5: lista todos os produtos em formato de tabela, na ordem do vetor
// (que deve estar ordenado pelo SKU), com o preço final calculado (RF10).
void listar_produtos(const Produto lista[], int quantidade);

// Base da função para aplicar desconto no valorFinal sem alterar o valorBase
double calcularPrecoFinal(double precoBase, double desconto);

#endif
