/*
 * ============================================================================
 *  ACHÔ - Sistema de Gestão de Catálogo de Produtos
 *  Módulo 5: Interface e Listagem                                   (main.c)
 * ============================================================================
 *
 *  Responsabilidades deste módulo:
 *    - RF01 / RNF03: carregar dados/produtos.txt ao iniciar (Módulo 1);
 *    - RNF05: garantir o vetor ordenado pelo SKU logo após a carga (Módulo 2);
 *    - RF09: exibir em loop o menu principal com as opções 1 a 6;
 *    - Tratar as entradas do menu (letras, números fora da faixa, linha vazia);
 *    - RF10: listar os produtos em tabela -> listar_produtos() em src/produto.c;
 *    - RF10: encerrar o sistema de forma segura na opção 6.
 *
 *  Integração com os outros módulos:
 *    - Módulo 1 (arquivos.h):  carregarProdutos() e salvarProdutos()
 *    - Módulo 2 (ordenacao.h): ordenarProdutos() e estaOrdenadoPorSku()
 *    - Módulo 3 (produto.h):   cadastrar_produto() e consultar_produto()
 *      (a inclusão passa pela fila de fila.h antes de ir para o catálogo)
 *    - Módulo 4 (produto.h):   editarProduto() e removerProduto()
 *    - Módulo 5 (produto.h):   listar_produtos()
 * ============================================================================
 */

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

#include "include/produto.h"
#include "include/arquivos.h"
#include "include/ordenacao.h"
#include "include/fila.h"

/* Linha de "=" do menu principal (40 caracteres). */
#define BORDA_MENU "========================================"


/* ============================================================================
 *  OPÇÕES DO MENU PRINCIPAL (RF09)
 * ========================================================================== */

enum {
    OPCAO_INVALIDA  = -1,
    OPCAO_INCLUIR   = 1,
    OPCAO_ALTERAR   = 2,
    OPCAO_EXCLUIR   = 3,
    OPCAO_CONSULTAR = 4,
    OPCAO_LISTAR    = 5,
    OPCAO_SAIR      = 6
};


/* ============================================================================
 *  CONFIGURAÇÃO DO CONSOLE
 * ========================================================================== */

#ifdef _WIN32
/* Página de código que o console usava antes do programa abrir. */
static UINT paginaDeCodigoOriginal = 0;

/* Devolve o console para a página de código original ao encerrar. */
static void restaurarConsole(void) {
    if (paginaDeCodigoOriginal != 0) {
        SetConsoleOutputCP(paginaDeCodigoOriginal);
    }
}
#endif

/*
 * No Windows o console usa por padrão a página de código 850 (ou 1252) e
 * mostraria "Op├º├úo" no lugar de "Opção". Como os arquivos-fonte estão
 * salvos em UTF-8, o console é configurado para exibir a saída em UTF-8.
 * Em Linux/macOS o terminal já é UTF-8 e nada precisa ser feito.
 */
static void configurarConsole(void) {
#ifdef _WIN32
    paginaDeCodigoOriginal = GetConsoleOutputCP();

    if (SetConsoleOutputCP(CP_UTF8)) {
        atexit(restaurarConsole);
    }
#endif
}


/* ============================================================================
 *  TRATAMENTO DE ENTRADAS
 * ========================================================================== */

/* Descarta o que sobrou na linha atual do teclado (até o '\n'). */
static void descartarRestoDaLinha(void) {
    int c;

    do {
        c = getchar();
    } while (c != '\n' && c != EOF);
}

/* Retorna 1 se o texto só tiver espaços, tabs ou quebras de linha. */
static int linhaEmBranco(const char *texto) {
    for (; *texto != '\0'; texto++) {
        if (!isspace((unsigned char) *texto)) {
            return 0;
        }
    }

    return 1;
}

/*
 * Lê a opção do menu de forma segura.
 *
 * Usa fgets + strtol no lugar de scanf("%d") porque:
 *   - scanf("%d") trava o menu em loop infinito quando o usuário digita letras;
 *   - scanf("%d") aceitaria "2abc" como 2. Aqui, "2abc" é recusado.
 *
 * Linhas em branco são ignoradas: as funções dos outros módulos usam scanf,
 * que deixa o '\n' sobrando no teclado. Sem isso, o menu leria essa sobra
 * como uma opção vazia logo depois de cada operação.
 *
 * Retorno:
 *   1 a 6          - opção válida digitada
 *   OPCAO_INVALIDA - texto que não é um número de 1 a 6
 *   OPCAO_SAIR     - fim da entrada (Ctrl+Z no Windows / Ctrl+D no Linux)
 */
static int lerOpcaoMenu(void) {
    char linha[32];
    char *fimDoNumero;
    long valor;

    do {
        if (fgets(linha, sizeof linha, stdin) == NULL) {
            printf("\n");
            return OPCAO_SAIR;
        }

        /* Linha maior que o buffer: descarta o restante e recusa. */
        if (strchr(linha, '\n') == NULL && !feof(stdin)) {
            descartarRestoDaLinha();
            return OPCAO_INVALIDA;
        }
    } while (linhaEmBranco(linha));

    valor = strtol(linha, &fimDoNumero, 10);

    /* Nenhum dígito foi lido (ex.: "abc"). */
    if (fimDoNumero == linha) {
        return OPCAO_INVALIDA;
    }

    /* Sobrou texto depois do número (ex.: "2abc"). Espaços no fim são aceitos. */
    while (isspace((unsigned char) *fimDoNumero)) {
        fimDoNumero++;
    }
    if (*fimDoNumero != '\0') {
        return OPCAO_INVALIDA;
    }

    if (valor < OPCAO_INCLUIR || valor > OPCAO_SAIR) {
        return OPCAO_INVALIDA;
    }

    return (int) valor;
}


/* ============================================================================
 *  MENU PRINCIPAL (RF09)
 * ========================================================================== */

/* Mensagem exibida uma vez, ao abrir o sistema, com o resultado da carga. */
static void exibirBoasVindas(int quantidade) {
    printf("\n%s\n", BORDA_MENU);
    printf("      ACHÔ - CATÁLOGO DE PRODUTOS\n");
    printf("%s\n", BORDA_MENU);

    if (quantidade > 0) {
        printf("%d produto(s) carregado(s) de %s\n", quantidade, obterCaminhoArquivo());
    } else {
        printf("Nenhum produto carregado de %s.\n", obterCaminhoArquivo());
        printf("Dica: execute o programa a partir da pasta raiz do projeto\n");
        printf("(a pasta que contém a pasta dados/).\n");
    }
}

/* Exibe o menu principal com as opções obrigatórias de 1 a 6. */
static void exibirMenu(int quantidade) {
    printf("\n%s\n", BORDA_MENU);
    printf("       SISTEMA DE CADASTRO - ACHÔ\n");
    printf("%s\n", BORDA_MENU);
    printf(" Produtos cadastrados: %d\n", quantidade);
    printf("----------------------------------------\n");
    printf(" 1 - Incluir\n");
    printf(" 2 - Alterar\n");
    printf(" 3 - Excluir\n");
    printf(" 4 - Consultar\n");
    printf(" 5 - Listar\n");
    printf(" 6 - Sair\n");
    printf("%s\n", BORDA_MENU);
    printf("Escolha uma opção: ");
    fflush(stdout);
}

/* ============================================================================
 *  PROGRAMA PRINCIPAL
 * ========================================================================== */

int main(void) {
    Produto lista[MAX_PRODUTOS];
    int quantidade;
    int opcao;
    int avisouFila = 0;

    // produtos confirmados que ainda vão entrar no catálogo
    FilaProdutos filaInclusao;
    inicializarFila(&filaInclusao);
    int linhasIgnoradas = 0;
    int copiaCriada = 0;

    configurarConsole();

    /* 1) Carga inicial dos registros do arquivo texto (RF01 / RNF03). */
    quantidade = carregarProdutosComRelatorio(lista, &linhasIgnoradas, &copiaCriada);

    // Avisa se alguma linha do arquivo não foi carregada
    if (linhasIgnoradas > 0) {
        printf("Aviso: %d linha(s) de %s foram ignoradas (dados inválidos, "
               "SKU repetido ou limite de %d produtos).\n",
               linhasIgnoradas, obterCaminhoArquivo(), MAX_PRODUTOS);
        if (copiaCriada) {
            printf("Uma cópia do arquivo original foi salva em %s.bak.\n",
                   obterCaminhoArquivo());
        } else {
            printf("Atenção: não foi possível criar a cópia %s.bak.\n",
                   obterCaminhoArquivo());
        }
    }

    /*
     * 2) Garante que o vetor está ordenado pelo SKU antes de qualquer busca
     *    binária (RNF05). Só ordena na memória, o arquivo é salvo
     *    ordenado na próxima inclusão, alteração ou exclusão.
     */
    if (!estaOrdenadoPorSku(lista, quantidade)) {
        ordenarProdutos(lista, quantidade);
    }

    exibirBoasVindas(quantidade);

    /* 3) Menu principal em loop até o usuário escolher 6 - Sair (RF09). */
    do {
        exibirMenu(quantidade);
        opcao = lerOpcaoMenu();

        // o aviso da fila só vale para o "6" digitado logo depois dele
        if (opcao != OPCAO_SAIR) {
            avisouFila = 0;
        }

        switch (opcao) {
            case OPCAO_INCLUIR:
                /* Protege o vetor estático contra estouro de memória. */
                if (quantidade >= MAX_PRODUTOS) {
                    printf("\nLimite de %d produtos atingido. "
                           "Exclua um produto antes de incluir outro.\n", MAX_PRODUTOS);
                } else {
                    cadastrar_produto(lista, &quantidade, &filaInclusao); /* Módulo 3 */
                }
                break;

            case OPCAO_ALTERAR:
                editarProduto(lista, quantidade);                  /* Módulo 4 */
                break;

            case OPCAO_EXCLUIR:
                removerProduto(lista, &quantidade);                /* Módulo 4 */
                break;

            case OPCAO_CONSULTAR:
                consultar_produto(lista, quantidade);              /* Módulo 3 */
                break;

            case OPCAO_LISTAR:
                listar_produtos(lista, quantidade);                /* Módulo 5 */
                break;

            case OPCAO_SAIR:
                // se a gravação falhou, ainda tem produto esperando na fila
                if (!filaVazia(&filaInclusao) && !avisouFila) {
                    printf("\nAtenção: %d produto(s) na fila ainda não foram salvos.\n",
                           filaInclusao.tamanho);
                    printf("Escolha 1 para tentar salvar de novo, "
                           "ou 6 outra vez para sair sem salvar.\n");
                    avisouFila = 1;
                    opcao = 0;   // não sai do menu ainda
                    break;
                }

                /*
                 * 4) Encerramento seguro (RF10). Não é preciso gravar aqui:
                 *    o arquivo já é regravado, ordenado, logo após cada
                 *    inclusão, alteração ou exclusão (RF02 / RNF04).
                 */
                printf("\nEncerrando o sistema... Os dados estão salvos em %s.\n",
                       obterCaminhoArquivo());
                printf("Até logo!\n");
                break;

            default:
                printf("\nOpção inválida! Digite um número de 1 a 6.\n");
                break;
        }
    } while (opcao != OPCAO_SAIR);

    return 0;
}
