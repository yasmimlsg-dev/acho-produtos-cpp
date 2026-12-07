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


/* ============================================================================
 *  MÓDULO 5 - LISTAGEM TABULAR (RF10)
 *
 *  Exibe todos os produtos em forma de tabela, ordenados pelo SKU, com o
 *  preço final calculado na hora (RN03), e um resumo do estoque no final.
 * ========================================================================== */

typedef enum {
    ESQUERDA,   /* textos (nome, categoria) */
    DIREITA     /* números (SKU, preços, desconto, estoque) */
} Alinhamento;

typedef struct {
    const char *titulo;
    int largura;              /* largura do conteúdo, em caracteres */
    Alinhamento alinhamento;
} Coluna;

/*
 * Todas as colunas da tabela ficam descritas neste único vetor. O cabeçalho,
 * as linhas separadoras e as linhas de produto usam este mesmo vetor; para
 * mudar a largura de uma coluna basta alterar um número aqui.
 */
static const Coluna COLUNAS[] = {
    { "SKU",          6, DIREITA  },
    { "Nome",        24, ESQUERDA },
    { "Categoria",   13, ESQUERDA },
    { "Preço base",  11, DIREITA  },
    { "Desconto",     8, DIREITA  },
    { "Preço final", 11, DIREITA  },
    { "Estoque",      7, DIREITA  }
};

#define NUM_COLUNAS ((int) (sizeof COLUNAS / sizeof COLUNAS[0]))

/*
 * Conta quantos caracteres um texto UTF-8 ocupa na tela.
 *
 * O printf("%-24s") conta bytes, não letras. Em UTF-8, letras acentuadas
 * ocupam 2 bytes ("Preço" tem 5 letras e 6 bytes), o que desalinharia a
 * tabela. Aqui os bytes de continuação (formato binário 10xxxxxx) não são
 * contados como uma nova letra.
 */
static int larguraTexto(const char *texto) {
    const unsigned char *p = (const unsigned char *) texto;
    int largura = 0;

    for (; *p != '\0'; p++) {
        if ((*p & 0xC0) != 0x80) {
            largura++;
        }
    }

    return largura;
}

/* Imprime o mesmo caractere várias vezes (usado para bordas e espaços). */
static void repetirCaractere(char caractere, int vezes) {
    for (int i = 0; i < vezes; i++) {
        putchar(caractere);
    }
}

/*
 * Imprime um texto ocupando exatamente "largura" caracteres na tela.
 *
 *  - ESQUERDA: completa com espaços à direita. Se o texto for maior que a
 *    coluna (ex.: nome muito comprido), corta e termina com "...".
 *  - DIREITA:  completa com espaços à esquerda. Números nunca são cortados,
 *    para que um preço não seja lido errado; no pior caso a linha estica.
 */
static void imprimirCelula(const char *texto, int largura, Alinhamento alinhamento) {
    int tamanho = larguraTexto(texto);

    if (tamanho <= largura) {
        if (alinhamento == DIREITA) {
            repetirCaractere(' ', largura - tamanho);
            printf("%s", texto);
        } else {
            printf("%s", texto);
            repetirCaractere(' ', largura - tamanho);
        }
        return;
    }

    if (alinhamento == DIREITA) {
        printf("%s", texto);
        return;
    }

    /* Texto maior que a coluna: imprime (largura - 3) letras e "...". */
    const unsigned char *p = (const unsigned char *) texto;
    int letras = 0;

    for (; *p != '\0'; p++) {
        /* Início de uma nova letra: para se já atingiu o limite. */
        if ((*p & 0xC0) != 0x80) {
            if (letras == largura - 3) {
                break;
            }
            letras++;
        }
        putchar(*p);
    }

    printf("...");
}

/* Largura total da tabela: conteúdo + 1 espaço de cada lado + separadores '|'. */
static int larguraTabela(void) {
    int total = NUM_COLUNAS - 1;

    for (int i = 0; i < NUM_COLUNAS; i++) {
        total += COLUNAS[i].largura + 2;
    }

    return total;
}

/* Linha de "=" com a largura da tabela. */
static void imprimirBordaTabela(void) {
    repetirCaractere('=', larguraTabela());
    putchar('\n');
}

/* Linha separadora no formato --------+----------+------ */
static void imprimirSeparadorTabela(void) {
    for (int i = 0; i < NUM_COLUNAS; i++) {
        if (i > 0) {
            putchar('+');
        }
        repetirCaractere('-', COLUNAS[i].largura + 2);
    }
    putchar('\n');
}

/* Imprime uma linha da tabela a partir do texto de cada coluna. */
static void imprimirLinhaTabela(const char *celulas[]) {
    for (int i = 0; i < NUM_COLUNAS; i++) {
        if (i > 0) {
            putchar('|');
        }
        putchar(' ');
        imprimirCelula(celulas[i], COLUNAS[i].largura, COLUNAS[i].alinhamento);
        putchar(' ');
    }
    putchar('\n');
}

/* Cabeçalho da tabela, com o título de cada coluna. */
static void imprimirCabecalhoTabela(void) {
    const char *titulos[NUM_COLUNAS];

    for (int i = 0; i < NUM_COLUNAS; i++) {
        titulos[i] = COLUNAS[i].titulo;
    }

    imprimirLinhaTabela(titulos);
}

/*
 * Imprime um produto como uma linha da tabela.
 * Os números são convertidos em texto com snprintf para que possam ser
 * alinhados à direita da mesma forma que os demais campos.
 * O preço final é calculado na hora (RN03); o precoBase não é alterado.
 */
static void imprimirLinhaProduto(const Produto *produto) {
    char sku[16];
    char precoBase[32];
    char desconto[16];
    char precoFinal[32];
    char estoque[16];

    snprintf(sku, sizeof sku, "%d", produto->sku);
    snprintf(precoBase, sizeof precoBase, "R$ %.2f", produto->precoBase);
    snprintf(desconto, sizeof desconto, "%.2f%%", produto->desconto);
    snprintf(precoFinal, sizeof precoFinal, "R$ %.2f",
             calcularPrecoFinal(produto->precoBase, produto->desconto));
    snprintf(estoque, sizeof estoque, "%d", produto->estoque);

    /* Mesma ordem do vetor COLUNAS. */
    const char *celulas[NUM_COLUNAS] = {
        sku,
        produto->nome,
        produto->categoria,
        precoBase,
        desconto,
        precoFinal,
        estoque
    };

    imprimirLinhaTabela(celulas);
}

/*
 * Lista todos os produtos em formato de tabela (RF10).
 *
 * O vetor já chega ordenado pelo SKU: ele é ordenado logo após a carga do
 * arquivo (main.c) e depois de cada inclusão/alteração (Módulos 3 e 4). Por
 * isso basta percorrê-lo do início ao fim. Ao final, mostra um resumo do estoque.
 */
void listar_produtos(const Produto lista[], int quantidade) {
    const char *titulo = "LISTAGEM DE PRODUTOS (ordenados por SKU)";
    long totalUnidades = 0;
    double valorEmEstoque = 0.0;

    printf("\n");
    imprimirBordaTabela();
    repetirCaractere(' ', (larguraTabela() - larguraTexto(titulo)) / 2);
    printf("%s\n", titulo);
    imprimirBordaTabela();

    if (lista == NULL || quantidade <= 0) {
        printf(" Nenhum produto cadastrado.\n");
        imprimirBordaTabela();
        return;
    }

    imprimirCabecalhoTabela();
    imprimirSeparadorTabela();

    for (int i = 0; i < quantidade; i++) {
        imprimirLinhaProduto(&lista[i]);

        totalUnidades += lista[i].estoque;
        valorEmEstoque += calcularPrecoFinal(lista[i].precoBase, lista[i].desconto)
                          * lista[i].estoque;
    }

    imprimirSeparadorTabela();
    printf(" Produtos cadastrados : %d\n", quantidade);
    printf(" Unidades em estoque  : %ld\n", totalUnidades);
    printf(" Valor em estoque     : R$ %.2f (pelo preço final)\n", valorEmEstoque);
    imprimirBordaTabela();
}
