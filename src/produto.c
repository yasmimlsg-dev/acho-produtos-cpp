#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <float.h>
#include <math.h>
#include <locale.h>

#include "../include/arquivos.h"
#include "../include/produto.h"
#include "../include/busca.h"
#include "../include/ordenacao.h"
#include "../include/fila.h"

// Regras da aplicação do desconto (RN03)
double calcularPrecoFinal(double precoBase, double desconto) {
    if (precoBase <= 0) {
        return 0;
    }

    // desconto fora de 0 a 100 fica no limite
    if (desconto < 0) {
        desconto = 0;
    }
    if (desconto > 100) {
        desconto = 100;
    }

    double valorDesconto = precoBase * desconto / 100.0;

    return precoBase - valorDesconto;
}

int buscarIndicePorSKU(const Produto produtos[], int quantidade, int skuProcurado) {
    return buscarProdutoPorSku(produtos, quantidade, skuProcurado);
}

static int lerLinha(const char *mensagem,
                    char destino[],
                    size_t capacidade) {

    size_t tamanho = 0;

    int caractere;
    int excedeu = 0;
    int terminouLinha = 0;
    int recebeuDados = 0;

    if (destino == NULL || capacidade == 0) {
        return LEITURA_ERRO;
    }

    printf("%s", mensagem);
    fflush(stdout);

    while (1) {

        caractere = getchar();

        if (caractere == EOF) {
            break;
        }

        if (caractere == '\n') {
            terminouLinha = 1;
            break;
        }

        /* Ignora CR de entradas Windows. */
        if (caractere == '\r') {
            continue;
        }

        recebeuDados = 1;

        /* Rejeita caractere NUL recebido na entrada. */
        if (caractere == '\0') {
            excedeu = 1;
            continue;
        }

        if (tamanho < capacidade - 1) {

            destino[tamanho++] = (char)caractere;

        } else {

            excedeu = 1;
        }
    }

    destino[tamanho] = '\0';

    if (caractere == EOF && ferror(stdin)) {
        return LEITURA_ERRO;
    }

    if (excedeu) {
        return LEITURA_EXCESSO;
    }

    if (!terminouLinha && !recebeuDados) {
        return LEITURA_FIM;
    }

    return LEITURA_OK;
}


/* Verifica se um texto possui somente espacos. */
static int somenteEspacos(const char texto[]) {

    size_t i;

    for (i = 0; texto[i] != '\0'; i++) {

        if (!isspace((unsigned char)texto[i])) {
            return 0;
        }
    }

    return 1;
}


/* ============================================================
   4. CONVERSAO DE VALORES NUMERICOS
   ============================================================ */

/*
 * Converte uma entrada para inteiro.
 * Rejeita valores fora do intervalo de int.
 */
static int converterInteiro(const char texto[],
                            int *valor) {

    char *fim;
    long numero;

    errno = 0;

    numero = strtol(texto, &fim, 10);

    if (fim == texto ||
        errno == ERANGE ||
        numero < INT_MIN ||
        numero > INT_MAX) {

        return 0;
    }

    while (isspace((unsigned char)*fim)) {
        fim++;
    }

    if (*fim != '\0') {
        return 0;
    }

    *valor = (int)numero;

    return 1;
}


/*
 * Converte decimal utilizando ponto.
 *
 * Exemplos aceitos:
 * 10
 * 10.50
 * .50
 * -10.50
 *
 * Nao aceita virgula ou notacao cientifica.
 * Nao depende de LC_NUMERIC.
 */
static int converterDoublePonto(const char texto[],
                                double *valor) {

    const unsigned char *p;

    long double acumulado = 0.0L;
    long double parcela;
    long double escala = 0.1L;

    int negativo = 0;
    int quantidadeDigitos = 0;
    int digito;

    p = (const unsigned char *)texto;

    /* Ignora espacos iniciais. */
    while (isspace(*p)) {
        p++;
    }

    /* Trata o sinal. */
    if (*p == '+' || *p == '-') {

        negativo = (*p == '-');

        p++;
    }

    /* Le a parte inteira. */
    while (isdigit(*p)) {

        digito = *p - '0';

        if (acumulado >
            ((long double)DBL_MAX - digito) / 10.0L) {

            return 0;
        }

        acumulado = acumulado * 10.0L + digito;

        quantidadeDigitos++;

        p++;
    }

    /* Le a parte decimal. */
    if (*p == '.') {

        p++;

        while (isdigit(*p)) {

            digito = *p - '0';

            parcela = digito * escala;

            if (acumulado >
                (long double)DBL_MAX - parcela) {

                return 0;
            }

            acumulado += parcela;

            escala *= 0.1L;

            quantidadeDigitos++;

            p++;
        }
    }

    if (quantidadeDigitos == 0) {
        return 0;
    }

    /* Ignora espacos finais. */
    while (isspace(*p)) {
        p++;
    }

    /* Rejeita caracteres adicionais. */
    if (*p != '\0') {
        return 0;
    }

    if (negativo) {
        acumulado = -acumulado;
    }

    if (!isfinite(acumulado) ||
        acumulado > (long double)DBL_MAX ||
        acumulado < -(long double)DBL_MAX) {

        return 0;
    }

    *valor = (double)acumulado;

    return isfinite(*valor);
}


// O arquivo guarda preco e desconto com duas casas (%.2f).
// Com mais casas o valor muda ao salvar (0.004 vira 0.00),
// entao nao deixamos digitar mais que duas.
static int temMaisDeDuasCasas(const char texto[]) {
    const char *ponto = strchr(texto, '.');
    int casas = 0;

    if (ponto == NULL) {
        return 0;
    }

    for (const char *p = ponto + 1; isdigit((unsigned char)*p); p++) {
        casas++;
    }

    return casas > 2;
}


/* ============================================================
   5. LEITURA DOS CAMPOS
   ============================================================ */

/*
 * Le um campo textual com capacidade exata.
 *
 * ENTER = mantem o valor original.
 *
 * Regras:
 * - Nao aceitar texto vazio.
 * - Nao aceitar somente espacos.
 * - Bloquear ';'.
 * - Preservar espacos internos.
 */
static int lerTextoOpcional(const char *mensagem,
                            char destino[],
                            size_t capacidade) {

    char *entrada;
    size_t tamanho;

    int resultado;

    if (destino == NULL || capacidade < 2) {
        return 0;
    }

    entrada = (char *)malloc(capacidade);

    if (entrada == NULL) {
        printf("Erro ao reservar memoria para leitura.\n");
        return 0;
    }

    while (1) {

        resultado = lerLinha(
            mensagem,
            entrada,
            capacidade
        );

        if (resultado == LEITURA_FIM ||
            resultado == LEITURA_ERRO) {

            free(entrada);
            return 0;
        }

        if (resultado == LEITURA_EXCESSO) {

            printf("Texto ultrapassa o limite permitido.\n");

            continue;
        }

        /* ENTER conserva o valor anterior. */
        if (entrada[0] == '\0') {

            free(entrada);
            return 1;
        }

        if (somenteEspacos(entrada)) {

            printf("O campo nao pode conter somente espacos.\n");

            continue;
        }

        if (strchr(entrada, ';') != NULL) {

            printf("O caractere ';' nao e permitido.\n");

            continue;
        }

        tamanho = strlen(entrada);

        memcpy(destino, entrada, tamanho + 1);

        free(entrada);

        return 1;
    }
}

/* Le um inteiro opcional. */
static int lerInteiroOpcional(const char *mensagem,
                              int *valor) {

    char entrada[TAM_BUFFER_NUMERICO];

    int resultado;
    int numero;

    while (1) {

        resultado = lerLinha(
            mensagem,
            entrada,
            sizeof(entrada)
        );

        if (resultado == LEITURA_FIM ||
            resultado == LEITURA_ERRO) {

            return 0;
        }

        if (resultado == LEITURA_EXCESSO) {

            printf("Entrada muito longa.\n");

            continue;
        }

        if (entrada[0] == '\0') {
            return 1;
        }

        if (!converterInteiro(entrada, &numero)) {

            printf("Informe um numero inteiro valido.\n");

            continue;
        }

        *valor = numero;

        return 1;
    }
}


/* Le um double opcional. */
static int lerDoubleOpcional(const char *mensagem,
                             double *valor) {

    char entrada[TAM_BUFFER_NUMERICO];

    double numero;
    int resultado;

    while (1) {

        resultado = lerLinha(
            mensagem,
            entrada,
            sizeof(entrada)
        );

        if (resultado == LEITURA_FIM ||
            resultado == LEITURA_ERRO) {

            return 0;
        }

        if (resultado == LEITURA_EXCESSO) {

            printf("Entrada muito longa.\n");

            continue;
        }

        if (entrada[0] == '\0') {
            return 1;
        }

        if (!converterDoublePonto(entrada, &numero)) {

            printf("Numero invalido. Utilize ponto decimal.\n");

            continue;
        }

        if (temMaisDeDuasCasas(entrada)) {

            printf("Use no maximo duas casas decimais (ex.: 199.90).\n");

            continue;
        }

        *valor = numero;

        return 1;
    }
}


/*
 * Le o SKU utilizado na localizacao.
 *
 * EOF ou erro de leitura retorna 0.
 */
static int lerSKUOriginal(int *sku) {

    char entrada[TAM_BUFFER_NUMERICO];

    int resultado;
    int numero;

    while (1) {

        resultado = lerLinha(
            "\nInforme o SKU do produto: ",
            entrada,
            sizeof(entrada)
        );

        if (resultado == LEITURA_FIM ||
            resultado == LEITURA_ERRO) {

            return 0;
        }

        if (resultado == LEITURA_EXCESSO) {

            printf("Entrada muito longa.\n");

            continue;
        }

        if (entrada[0] == '\0') {

            printf("O SKU e obrigatorio.\n");

            continue;
        }

        if (!converterInteiro(entrada, &numero) ||
            numero <= 0) {

            printf("Informe um SKU inteiro maior que zero.\n");

            continue;
        }

        *sku = numero;

        return 1;
    }
}


/* ============================================================
   6. VALIDACAO DOS CAMPOS DO PRODUTO
   ============================================================ */

/*
 * Valida nome e categoria.
 *
 * A capacidade vem diretamente da struct compartilhada.
 */
static int validarTexto(const char campo[],
                        size_t capacidade,
                        const char nomeCampo[]) {

    size_t i;
    int possuiConteudo = 0;

    if (capacidade == 0 ||
        memchr(campo, '\0', capacidade) == NULL) {

        printf("%s ultrapassa o limite permitido.\n", nomeCampo);

        return 0;
    }

    if (campo[0] == '\0') {

        printf("%s nao pode ser vazio.\n", nomeCampo);

        return 0;
    }

    for (i = 0; campo[i] != '\0'; i++) {

        if (campo[i] == ';') {

            printf("%s nao pode conter ';'.\n", nomeCampo);

            return 0;
        }

        if (!isspace((unsigned char)campo[i])) {
            possuiConteudo = 1;
        }
    }

    if (!possuiConteudo) {

        printf("%s nao pode conter somente espacos.\n", nomeCampo);

        return 0;
    }

    return 1;
}


/*
 * Valida o registro completo.
 *
 * Regras:
 * SKU > 0
 * Nome e categoria validos
 * Preco finito e > 0
 * Desconto finito entre 0 e 100
 * Estoque >= 0
 */
static int validarProdutoEditado(const Produto *produto) {

    if (produto->sku <= 0) {

        printf("SKU deve ser maior que zero.\n");

        return 0;
    }

    if (!validarTexto(
            produto->nome,
            sizeof(produto->nome),
            "Nome")) {

        return 0;
    }

    if (!validarTexto(
            produto->categoria,
            sizeof(produto->categoria),
            "Categoria")) {

        return 0;
    }

    if (!isfinite(produto->precoBase) ||
        produto->precoBase <= 0.0) {

        printf("Preco base deve ser finito e maior que zero.\n");

        return 0;
    }

    if (!isfinite(produto->desconto) ||
        produto->desconto < 0.0 ||
        produto->desconto > 100.0) {

        printf("Desconto deve estar entre 0 e 100.\n");

        return 0;
    }

    if (produto->estoque < 0) {

        printf("Estoque nao pode ser negativo.\n");

        return 0;
    }

    return 1;
}


/* ============================================================
   7. EXIBICAO DOS DADOS
   ============================================================ */

/*
 * Imprime double com ponto decimal na apresentacao.
 * Nao modifica a localidade global do programa.
 */
static void imprimirDoublePonto(double valor) {

    char buffer[400];

    const struct lconv *configuracao;

    const char *separador;

    char *posicao;

    size_t tamanhoSeparador;

    int resultado;

    resultado = snprintf(
        buffer,
        sizeof(buffer),
        "%.2f",
        valor
    );

    if (resultado < 0 ||
        (size_t)resultado >= sizeof(buffer)) {

        printf("Valor indisponivel");
        return;
    }

    configuracao = localeconv();

    if (configuracao == NULL ||
        configuracao->decimal_point == NULL) {

        printf("%s", buffer);
        return;
    }

    separador = configuracao->decimal_point;

    if (strcmp(separador, ".") == 0) {

        printf("%s", buffer);

        return;
    }

    tamanhoSeparador = strlen(separador);

    if (tamanhoSeparador == 0) {

        printf("%s", buffer);

        return;
    }

    posicao = strstr(buffer, separador);

    if (posicao == NULL) {

        printf("%s", buffer);

        return;
    }

    fwrite(
        buffer,
        1,
        (size_t)(posicao - buffer),
        stdout
    );

    putchar('.');

    printf("%s", posicao + tamanhoSeparador);
}


/* Exibe todos os campos do produto. */
static void exibirProduto(const Produto *produto) {

    printf("SKU: %d\n", produto->sku);

    printf("Nome: %s\n", produto->nome);

    printf("Categoria: %s\n", produto->categoria);

    printf("Preco base: ");
    imprimirDoublePonto(produto->precoBase);
    printf("\n");

    printf("Desconto: ");
    imprimirDoublePonto(produto->desconto);
    printf("%%\n");

    printf("Estoque: %d\n", produto->estoque);
}


/* Exibe dados originais e novos dados. */
static void exibirPrevia(const Produto *original,
                         const Produto *novo) {

    printf("\n========== DADOS ORIGINAIS ==========\n");

    exibirProduto(original);

    printf("\n========== NOVOS DADOS ==============\n");

    exibirProduto(novo);

    printf("\n=====================================\n");
}


/* ============================================================
   8. CONFIRMACAO COMPARTILHADA S/N
   ============================================================ */

/*
 * Funcao compartilhada pela edicao e remocao.
 *
 * Retornos:
 *  1 = confirmou.
 *  0 = cancelou.
 * -1 = EOF ou erro de leitura.
 *
 * Entrada invalida provoca nova solicitacao.
 */
static int confirmarSimNao(const char *mensagem) {

    char resposta[32];

    char *inicio;
    char *fim;

    int resultado;

    while (1) {

        resultado = lerLinha(
            mensagem,
            resposta,
            sizeof(resposta)
        );

        if (resultado == LEITURA_FIM ||
            resultado == LEITURA_ERRO) {

            return -1;
        }

        if (resultado == LEITURA_EXCESSO) {

            printf("Resposta muito longa. Digite S ou N.\n");

            continue;
        }

        inicio = resposta;

        /* Remove espacos iniciais. */
        while (isspace((unsigned char)*inicio)) {
            inicio++;
        }

        fim = inicio + strlen(inicio);

        /* Remove espacos finais. */
        while (fim > inicio &&
               isspace((unsigned char)*(fim - 1))) {

            fim--;
        }

        *fim = '\0';

        if (strlen(inicio) != 1) {

            printf("Digite somente S ou N.\n");

            continue;
        }

        if (toupper((unsigned char)*inicio) == 'S') {
            return 1;
        }

        if (toupper((unsigned char)*inicio) == 'N') {
            return 0;
        }

        printf("Resposta invalida. Digite S ou N.\n");
    }
}


/* Adaptador da confirmacao utilizada pela edicao. */
static int confirmarEdicao(void) {

    return confirmarSimNao(
        "\nConfirma a alteracao? (S/N): "
    );
}


/* Adaptador da confirmacao utilizada pela remocao. */
static int confirmarRemocao(void) {

    return confirmarSimNao(
        "\nConfirma a remocao? (S/N): "
    );
}


/* ============================================================
   9. CALCULO DA POSICAO DE DESTINO - EDICAO
   ============================================================ */

/*
 * Conta quantos produtos possuem SKU menor que o novo SKU,
 * desconsiderando o registro original.
 *
 * O resultado corresponde ao indice de destino.
 */
static int buscarPosicaoInsercao(const Produto produtos[],
                                 int quantidade,
                                 int indiceOriginal,
                                 int novoSKU) {

    int i;

    int destino = 0;

    for (i = 0; i < quantidade; i++) {

        if (i == indiceOriginal) {
            continue;
        }

        if (produtos[i].sku < novoSKU) {
            destino++;
        }
    }

    return destino;
}


/* ============================================================
   10. DESLOCAMENTO E RESTAURACAO - EDICAO
   ============================================================ */

/*
 * Aplica a edicao no vetor.
 *
 * d < o: desloca para a direita.
 * d > o: desloca para a esquerda.
 * d = o: substitui o registro.
 *
 * Todos os indices permanecem em [0, quantidade - 1].
 */
static void aplicarDeslocamentoEdicao(
    Produto produtos[],
    int indiceOriginal,
    int indiceDestino,
    const Produto *novo) {

    int i;

    /* Destino anterior: desloca para a direita. */
    if (indiceDestino < indiceOriginal) {

        for (i = indiceOriginal;
             i > indiceDestino;
             i--) {

            produtos[i] = produtos[i - 1];
        }

        produtos[indiceDestino] = *novo;
    }

    /* Destino posterior: desloca para a esquerda. */
    else if (indiceDestino > indiceOriginal) {

        for (i = indiceOriginal;
             i < indiceDestino;
             i++) {

            produtos[i] = produtos[i + 1];
        }

        produtos[indiceDestino] = *novo;
    }

    /* Mesmo indice: apenas substitui. */
    else {

        produtos[indiceOriginal] = *novo;
    }
}


/*
 * Desfaz os deslocamentos da edicao caso a persistencia falhe.
 */
static void restaurarDeslocamentoEdicao(
    Produto produtos[],
    int indiceOriginal,
    int indiceDestino,
    const Produto *original) {

    int i;

    /* Desfaz destino anterior. */
    if (indiceDestino < indiceOriginal) {

        for (i = indiceDestino;
             i < indiceOriginal;
             i++) {

            produtos[i] = produtos[i + 1];
        }

        produtos[indiceOriginal] = *original;
    }

    /* Desfaz destino posterior. */
    else if (indiceDestino > indiceOriginal) {

        for (i = indiceDestino;
             i > indiceOriginal;
             i--) {

            produtos[i] = produtos[i - 1];
        }

        produtos[indiceOriginal] = *original;
    }

    /* Restaura quando nao houve deslocamento. */
    else {

        produtos[indiceOriginal] = *original;
    }
}


/* ============================================================
   11. RECEBIMENTO DOS NOVOS DADOS - EDICAO
   ============================================================ */

/*
 * A struct temporaria ja comeca com os valores originais.
 * ENTER mantem o campo sem alteracao.
 */
static int receberNovosDados(Produto *novo) {

    printf("\nInforme os novos dados.\n");

    printf("Pressione ENTER para manter o valor atual.\n\n");

    if (!lerInteiroOpcional(
            "Novo SKU: ",
            &novo->sku)) {

        return 0;
    }

    if (!lerTextoOpcional(
            "Novo nome: ",
            novo->nome,
            sizeof(novo->nome))) {

        return 0;
    }

    if (!lerTextoOpcional(
            "Nova categoria: ",
            novo->categoria,
            sizeof(novo->categoria))) {

        return 0;
    }

    if (!lerDoubleOpcional(
            "Novo preco base: ",
            &novo->precoBase)) {

        return 0;
    }

    if (!lerDoubleOpcional(
            "Novo desconto: ",
            &novo->desconto)) {

        return 0;
    }

    if (!lerInteiroOpcional(
            "Novo estoque: ",
            &novo->estoque)) {

        return 0;
    }

    return 1;
}


/* ============================================================
   12. PONTO UNICO DE INTEGRACAO COM A PERSISTENCIA
   ============================================================ */

/*
 * CONTRATO ESPERADO:
 *
 * int salvarProdutos(const Produto produtos[], int quantidade);
 *
 * Esta funcao e o unico ponto do Modulo 4 que chama a
 * persistencia.
 *
 * Ajustar somente este adaptador quando receber o contrato
 * definitivo da equipe.
 *
 * A persistencia deve:
 * - Receber vetor e quantidade valida.
 * - Aceitar quantidade zero.
 * - Gravar em arquivo temporario.
 * - Preservar o TXT original em caso de falha.
 * - Substituir o original somente apos sucesso.
 *
 * O Modulo 4 nao conhece indices nem detalhes de arquivos.
 */
static int persistirProdutosAtualizados(
    const Produto produtos[],
    int quantidade) {

    int retorno;

    retorno = salvarProdutos(produtos, quantidade);

    return (retorno == PERSISTENCIA_RETORNO_SUCESSO);
}


/* ============================================================
   12-B. CADASTRO E CONSULTA (MODULO 3)
   ============================================================ */

// Usa o lerLinha da edicao em vez do scanf. Se o usuario digitar
// letra no lugar de numero, pergunta de novo e nao estraga os
// proximos campos.

static int lerInteiro(const char *mensagem, int *valor) {
    char entrada[TAM_BUFFER_NUMERICO];

    while (1) {
        int r = lerLinha(mensagem, entrada, sizeof(entrada));

        if (r == LEITURA_FIM || r == LEITURA_ERRO) {
            return 0;
        }
        if (r == LEITURA_OK && converterInteiro(entrada, valor)) {
            return 1;
        }

        printf("Digite apenas numeros inteiros.\n");
    }
}

static int lerDecimal(const char *mensagem, double *valor) {
    char entrada[TAM_BUFFER_NUMERICO];

    while (1) {
        int r = lerLinha(mensagem, entrada, sizeof(entrada));

        if (r == LEITURA_FIM || r == LEITURA_ERRO) {
            return 0;
        }

        if (r != LEITURA_OK || !converterDoublePonto(entrada, valor)) {
            printf("Numero invalido. Use ponto (ex.: 199.90).\n");
        } else if (temMaisDeDuasCasas(entrada)) {
            printf("Use no maximo duas casas decimais (ex.: 199.90).\n");
        } else {
            return 1;
        }
    }
}

// validarTexto ja recusa texto vazio e ';' (o ';' quebra o arquivo)
static int lerTexto(const char *mensagem, char destino[], size_t tamanho,
                    const char *campo) {
    while (1) {
        int r = lerLinha(mensagem, destino, tamanho);

        if (r == LEITURA_FIM || r == LEITURA_ERRO) {
            return 0;
        }

        if (r == LEITURA_EXCESSO) {
            printf("%s muito grande (maximo %d caracteres).\n",
                   campo, (int)tamanho - 1);
        } else if (validarTexto(destino, tamanho, campo)) {
            return 1;
        }
    }
}

// RN01: SKU positivo e sem repetir, nem no catalogo nem na fila
static int lerSkuNovo(const Produto lista[], int quantidade,
                      const FilaProdutos *fila, int *sku) {
    while (1) {
        if (!lerInteiro("Digite o codigo SKU do produto: ", sku)) {
            return 0;
        }

        if (*sku <= 0) {
            printf("Informe um SKU inteiro maior que zero.\n");
        } else if (skuExiste(lista, quantidade, *sku)) {
            printf("SKU %d ja cadastrado. Informe outro SKU.\n", *sku);
        } else if (skuNaFila(fila, *sku)) {
            printf("SKU %d ja esta na fila de inclusao. Informe outro SKU.\n", *sku);
        } else {
            return 1;
        }
    }
}

static int lerPreco(double *preco) {
    while (1) {
        if (!lerDecimal("Digite o preco base do produto (ex.: 199.90): R$ ", preco)) {
            return 0;
        }
        if (*preco > 0) {
            return 1;
        }
        printf("O preco precisa ser maior que zero.\n");
    }
}

static int lerDesconto(double *desconto) {
    while (1) {
        if (!lerDecimal("Digite o percentual de desconto (0 a 100): ", desconto)) {
            return 0;
        }
        if (*desconto >= 0 && *desconto <= 100) {
            return 1;
        }
        printf("O desconto precisa estar entre 0 e 100.\n");
    }
}

static int lerEstoque(int *estoque) {
    while (1) {
        if (!lerInteiro("Digite a quantidade em estoque: ", estoque)) {
            return 0;
        }
        if (*estoque >= 0) {
            return 1;
        }
        printf("O estoque nao pode ser negativo.\n");
    }
}

// Le todos os campos e mostra o produto para conferir.
// Retorna 0 se a entrada acabou no meio.
static int lerNovoProduto(const Produto lista[], int quantidade,
                          const FilaProdutos *fila, Produto *novo) {
    memset(novo, 0, sizeof(*novo));

    int ok = lerSkuNovo(lista, quantidade, fila, &novo->sku)
          && lerTexto("Digite o nome do produto: ",
                      novo->nome, sizeof(novo->nome), "Nome")
          && lerTexto("Digite a categoria do produto: ",
                      novo->categoria, sizeof(novo->categoria), "Categoria")
          && lerPreco(&novo->precoBase)
          && lerDesconto(&novo->desconto)
          && lerEstoque(&novo->estoque);

    if (!ok) {
        return 0;
    }

    printf("\n========== DADOS DO PRODUTO ==========\n");
    exibirProduto(novo);
    printf("Preco final: ");
    imprimirDoublePonto(calcularPrecoFinal(novo->precoBase, novo->desconto));
    printf("\n");

    return 1;
}

// Tira o produto da lista se nao conseguiu salvar
static void desfazerInclusao(Produto lista[], int *quantidade, int sku) {
    int pos = buscarProdutoPorSku(lista, *quantidade, sku);

    if (pos == -1) {
        return;
    }

    for (int i = pos; i < *quantidade - 1; i++) {
        lista[i] = lista[i + 1];
    }
    (*quantidade)--;
}

// Tira os produtos da fila, um por um, na ordem em que chegaram,
// e coloca no catalogo. No final ordena por SKU e salva no arquivo.
static void processarFila(Produto lista[], int *quantidade, FilaProdutos *fila) {
    Produto incluidos[MAX_PRODUTOS];
    int totalIncluidos = 0;
    Produto p;

    if (*quantidade + fila->tamanho > MAX_PRODUTOS) {
        printf("\nNao cabe tudo no catalogo (limite de %d produtos).\n", MAX_PRODUTOS);
        return;
    }

    printf("\n========== PROCESSANDO A FILA ==========\n");
    mostrarFila(fila);

    while (desenfileirar(fila, &p)) {
        // enquanto o produto esperava, uma alteracao pode ter
        // usado o mesmo SKU no catalogo
        if (skuExiste(lista, *quantidade, p.sku)) {
            printf("SKU %d ja existe no catalogo. Produto descartado.\n", p.sku);
            continue;
        }

        lista[*quantidade] = p;
        (*quantidade)++;
        incluidos[totalIncluidos] = p;
        totalIncluidos++;

        printf("Saiu da fila: SKU %d - %s\n", p.sku, p.nome);
    }

    if (totalIncluidos == 0) {
        return;
    }

    ordenarProdutos(lista, *quantidade);

    // se nao salvou, tira do catalogo e devolve tudo para a fila
    // na mesma ordem, para tentar de novo depois
    if (!persistirProdutosAtualizados(lista, *quantidade)) {
        for (int i = 0; i < totalIncluidos; i++) {
            desfazerInclusao(lista, quantidade, incluidos[i].sku);
            enfileirar(fila, incluidos[i]);
        }

        printf("\nFalha ao salvar os produtos. %d produto(s) voltaram para a fila.\n",
               totalIncluidos);
        printf("Escolha a opcao 1 de novo para tentar salvar.\n");
        return;
    }

    printf("\n%d produto(s) cadastrado(s) com sucesso!\n", totalIncluidos);
}

// Cadastra produtos. Cada produto confirmado entra na fila e,
// quando o usuario termina, a fila e processada e salva.
void cadastrar_produto(Produto lista[], int *quantidade, FilaProdutos *fila) {
    Produto novo;
    int continuar = 1;

    if (lista == NULL || quantidade == NULL || fila == NULL) {
        return;
    }

    printf("\n========== CADASTRO DO PRODUTO ==========\n");

    if (!filaVazia(fila)) {
        printf("Tem produto que nao foi salvo na ultima tentativa.\n");
        mostrarFila(fila);
        continuar = confirmarSimNao("Deseja cadastrar mais produtos antes de salvar? (S/N): ") == 1;
    }

    while (continuar) {
        if (*quantidade + fila->tamanho >= MAX_PRODUTOS) {
            printf("\nLimite de %d produtos atingido.\n", MAX_PRODUTOS);
            break;
        }

        if (!lerNovoProduto(lista, *quantidade, fila, &novo)) {
            printf("\nCadastro cancelado.\n");
            break;
        }

        if (confirmarSimNao("\nDeseja confirmar o cadastro? (S/N): ") == 1) {
            enfileirar(fila, novo);
            printf("\nSKU %d entrou na fila.\n", novo.sku);
            mostrarFila(fila);
        } else {
            printf("\nCadastro cancelado!\n");
        }

        continuar = confirmarSimNao("\nDeseja cadastrar outro produto? (S/N): ") == 1;
    }

    if (filaVazia(fila)) {
        return;
    }

    processarFila(lista, quantidade, fila);
}

// Consulta um produto pelo SKU.
void consultar_produto(const Produto lista[], int quantidade) {
    int sku;

    printf("\n========== CONSULTA DE PRODUTO ==========\n");

    if (lista == NULL || quantidade <= 0) {
        printf("\nNao existem produtos cadastrados.\n");
        return;
    }

    if (!lerSKUOriginal(&sku)) {
        printf("\nConsulta cancelada.\n");
        return;
    }

    int pos = buscarProdutoPorSku(lista, quantidade, sku);

    if (pos == -1) {
        printf("\nProduto nao encontrado!\n");
        return;
    }

    printf("\n========== DADOS DO PRODUTO ==========\n");
    exibirProduto(&lista[pos]);
    printf("Preco final: ");
    imprimirDoublePonto(calcularPrecoFinal(lista[pos].precoBase,
                                           lista[pos].desconto));
    printf("\n");
}


/* ============================================================
   13. FUNCAO PUBLICA - EDICAO DE PRODUTOS
   ============================================================ */

/*
 * editarProduto
 *
 * Parametros:
 * produtos   = vetor principal.
 * quantidade = quantidade atual de produtos validos.
 *
 * Retornos:
 * EDICAO_SUCESSO
 * EDICAO_CANCELADA
 * EDICAO_NAO_ENCONTRADO
 * EDICAO_ERRO
 */
int editarProduto(Produto produtos[], int quantidade) {

    Produto original;
    Produto novo;

    int skuOriginal;

    int indiceOriginal;
    int indiceDestino;
    int indiceDuplicado;

    int confirmacao;

    /* Valida os parametros. */
    if (produtos == NULL ||
        quantidade < 0 ||
        quantidade > MAX_PRODUTOS) {

        printf("\nErro: parametros invalidos.\n");

        return EDICAO_ERRO;
    }

    /* Trata vetor vazio antes de solicitar SKU. */
    if (quantidade == 0) {

        printf("\nNao existem produtos cadastrados.\n");

        return EDICAO_NAO_ENCONTRADO;
    }

    /* Recebe o SKU original. */
    if (!lerSKUOriginal(&skuOriginal)) {

        printf("\nErro na leitura do SKU.\n");

        return EDICAO_ERRO;
    }

    /* Localiza pela busca binaria da Etapa 2. */
    indiceOriginal = buscarIndicePorSKU(
        produtos,
        quantidade,
        skuOriginal
    );

    if (indiceOriginal < 0) {

        printf("\nProduto nao encontrado.\n");

        return EDICAO_NAO_ENCONTRADO;
    }

    /* Preserva o registro original. */
    original = produtos[indiceOriginal];

    novo = original;

    printf("\n========== PRODUTO LOCALIZADO ==========\n");

    exibirProduto(&original);

    /* Recebe os novos dados. */
    if (!receberNovosDados(&novo)) {

        printf("\nFalha na leitura dos dados.\n");

        return EDICAO_ERRO;
    }

    /* Valida todos os campos. */
    if (!validarProdutoEditado(&novo)) {

        printf("\nEdicao interrompida: dados invalidos.\n");

        return EDICAO_ERRO;
    }

    /*
     * Verifica duplicidade somente quando o SKU muda.
     * O proprio registro nao sera acusado de duplicidade.
     */
    if (novo.sku != original.sku) {

        indiceDuplicado = buscarIndicePorSKU(
            produtos,
            quantidade,
            novo.sku
        );

        if (indiceDuplicado >= 0) {

            printf("\nErro: SKU ja cadastrado.\n");

            return EDICAO_ERRO;
        }
    }

    /* Calcula o destino do produto. */
    if (novo.sku != original.sku) {

        indiceDestino = buscarPosicaoInsercao(
            produtos,
            quantidade,
            indiceOriginal,
            novo.sku
        );

    } else {

        indiceDestino = indiceOriginal;
    }

    /* Confere os limites do vetor. */
    if (indiceOriginal < 0 ||
        indiceOriginal >= quantidade ||
        indiceDestino < 0 ||
        indiceDestino >= quantidade) {

        printf("\nErro: posicao invalida.\n");

        return EDICAO_ERRO;
    }

    /* Apresenta a previa antes da confirmacao. */
    exibirPrevia(&original, &novo);

    confirmacao = confirmarEdicao();

    if (confirmacao == 0) {

        printf("\nEdicao cancelada.\n");

        return EDICAO_CANCELADA;
    }

    if (confirmacao < 0) {

        printf("\nErro na confirmacao.\n");

        return EDICAO_ERRO;
    }

    /* Prepara a alteracao no vetor. */
    aplicarDeslocamentoEdicao(
        produtos,
        indiceOriginal,
        indiceDestino,
        &novo
    );

    /* Solicita persistencia. */
    if (!persistirProdutosAtualizados(
            produtos,
            quantidade)) {

        /* Restaura os dados se a gravacao falhar. */
        restaurarDeslocamentoEdicao(
            produtos,
            indiceOriginal,
            indiceDestino,
            &original
        );

        printf("\nFalha ao salvar os produtos.\n");

        printf("Registro original restaurado em memoria.\n");

        return EDICAO_ERRO;
    }

    printf("\nProduto atualizado com sucesso!\n");

    return EDICAO_SUCESSO;
}


/* ============================================================
   14. DESLOCAMENTO - REMOCAO
   ============================================================ */

/*
 * Desloca os registros posteriores para a esquerda.
 *
 * indiceOriginal = posicao do produto removido.
 * quantidadeAnterior = quantidade antes da remocao.
 *
 * Atualiza a quantidade para n - 1.
 *
 * Se o produto for o ultimo, nao existe deslocamento.
 */
static void aplicarRemocao(
    Produto produtos[],
    int indiceOriginal,
    int quantidadeAnterior,
    int *quantidade) {

    int i;

    for (i = indiceOriginal;
         i < quantidadeAnterior - 1;
         i++) {

        produtos[i] = produtos[i + 1];
    }

    *quantidade = quantidadeAnterior - 1;
}


/* ============================================================
   15. RESTAURACAO - REMOCAO
   ============================================================ */

/*
 * Restaura a remocao caso a persistencia falhe.
 *
 * Primeiro recupera a quantidade original.
 *
 * Se o produto removido era o ultimo:
 * restaura diretamente o registro.
 *
 * Caso contrario:
 * desloca para a direita de n - 1 ate o + 1.
 */
static void restaurarRemocao(
    Produto produtos[],
    int indiceOriginal,
    int quantidadeAnterior,
    int *quantidade,
    const Produto *original) {

    int i;

    /* Recupera a quantidade original. */
    *quantidade = quantidadeAnterior;

    /*
     * Caso especial: produto removido era o ultimo.
     * Nao ha deslocamentos a desfazer.
     */
    if (indiceOriginal == quantidadeAnterior - 1) {

        produtos[indiceOriginal] = *original;

        return;
    }

    /*
     * Desfaz o deslocamento para a esquerda.
     *
     * Comeca no ultimo indice antigo.
     * Termina imediatamente depois do indice removido.
     */
    for (i = quantidadeAnterior - 1;
         i > indiceOriginal;
         i--) {

        produtos[i] = produtos[i - 1];
    }

    /* Recoloca o registro original. */
    produtos[indiceOriginal] = *original;
}


/* ============================================================
   16. LIMPEZA DA ULTIMA POSICAO - REMOCAO
   ============================================================ */

/*
 * Limpa a antiga ultima posicao do vetor.
 *
 * Executar somente depois do sucesso da persistencia.
 *
 * Usa Produto zerado, sem acessar indices invalidos.
 *
 * Quantidade anterior = 1:
 * limpa indice 0.
 *
 * Quantidade anterior = 100:
 * limpa indice 99.
 */
static void limparUltimaPosicao(
    Produto produtos[],
    int quantidadeAnterior) {

    Produto vazio = {0};

    int indiceUltimo;

    if (produtos == NULL ||
        quantidadeAnterior <= 0 ||
        quantidadeAnterior > MAX_PRODUTOS) {

        return;
    }

    indiceUltimo = quantidadeAnterior - 1;

    produtos[indiceUltimo] = vazio;
}


/* ============================================================
   17. FUNCAO PUBLICA - REMOCAO DE PRODUTOS
   ============================================================ */

/*
 * removerProduto
 *
 * Parametros:
 * produtos   = vetor principal.
 * quantidade = endereco da quantidade atual.
 *
 * Retornos:
 * REMOCAO_SUCESSO
 * REMOCAO_CANCELADA
 * REMOCAO_NAO_ENCONTRADO
 * REMOCAO_ERRO
 */
int removerProduto(Produto produtos[], int *quantidade) {

    Produto original;

    int quantidadeAnterior;

    int skuProcurado;

    int indiceOriginal;

    int confirmacao;

    /* 1. Valida os ponteiros. */
    if (produtos == NULL || quantidade == NULL) {

        printf("\nErro: parametro nulo.\n");

        return REMOCAO_ERRO;
    }

    /* 2. Valida a quantidade. */
    if (*quantidade < 0 ||
        *quantidade > MAX_PRODUTOS) {

        printf("\nErro: quantidade invalida.\n");

        return REMOCAO_ERRO;
    }

    /*
     * 3. Trata vetor vazio antes de solicitar SKU
     * ou executar a busca binaria.
     */
    if (*quantidade == 0) {

        printf("\nNao existem produtos cadastrados.\n");

        return REMOCAO_NAO_ENCONTRADO;
    }

    quantidadeAnterior = *quantidade;

    /* 4. Recebe o SKU de identificacao. */
    if (!lerSKUOriginal(&skuProcurado)) {

        printf("\nErro na leitura do SKU.\n");

        return REMOCAO_ERRO;
    }

    /* 5. Localiza o produto pela busca binaria. */
    indiceOriginal = buscarIndicePorSKU(
        produtos,
        quantidadeAnterior,
        skuProcurado
    );

    if (indiceOriginal < 0) {

        printf("\nProduto nao encontrado.\n");

        return REMOCAO_NAO_ENCONTRADO;
    }

    /* 6. Guarda uma unica copia do produto original. */
    original = produtos[indiceOriginal];

    /* 7. Exibe todos os dados do produto. */
    printf("\n========== PRODUTO LOCALIZADO ==========\n");

    exibirProduto(&original);

    printf("\n=========================================\n");

    /* 8. Solicita confirmacao explicita. */
    confirmacao = confirmarRemocao();

    if (confirmacao == 0) {

        printf("\nRemocao cancelada.\n");

        return REMOCAO_CANCELADA;
    }

    if (confirmacao < 0) {

        printf("\nErro na confirmacao da remocao.\n");

        return REMOCAO_ERRO;
    }

    /*
     * 9. Prepara a remocao.
     *
     * Desloca os registros posteriores para a esquerda.
     * Atualiza a quantidade para n - 1.
     *
     * A antiga ultima posicao permanece intacta
     * para permitir a restauracao.
     */
    aplicarRemocao(
        produtos,
        indiceOriginal,
        quantidadeAnterior,
        quantidade
    );

    /*
     * 10. Solicita a persistencia.
     *
     * A funcao recebe somente vetor e quantidade.
     */
    if (!persistirProdutosAtualizados(
            produtos,
            *quantidade)) {

        /*
         * 11. Falha na gravacao.
         *
         * Restaura:
         * - quantidade;
         * - registros deslocados;
         * - produto original.
         */
        restaurarRemocao(
            produtos,
            indiceOriginal,
            quantidadeAnterior,
            quantidade,
            &original
        );

        printf("\nFalha ao salvar os produtos.\n");

        printf("Registro original restaurado em memoria.\n");

        return REMOCAO_ERRO;
    }

    /*
     * 12. Persistencia concluida.
     *
     * Agora e seguro limpar a antiga ultima posicao.
     */
    limparUltimaPosicao(
        produtos,
        quantidadeAnterior
    );

    printf("\nProduto removido com sucesso!\n");

    return REMOCAO_SUCESSO;
}


/* ============================================================
   FIM DO MODULO 4
   ============================================================ */

/*
 * FUNCOES PUBLICAS:
 *
 * int editarProduto(Produto produtos[], int quantidade);
 *
 * int removerProduto(Produto produtos[], int *quantidade);
 *
 * FUNCOES REUTILIZADAS:
 *
 * - buscarIndicePorSKU
 * - confirmarSimNao
 * - exibirProduto
 * - persistirProdutosAtualizados
 *
 * Nao implementar main() neste arquivo.
 */


/* ============================================================================
 *  MÓDULO 5 - LISTAGEM TABULAR (RF10)
 *
 *  Exibe todos os produtos em forma de tabela, ordenados pelo SKU, com o
 *  preço final calculado na hora (RN03), e um resumo do estoque no final.
 * ========================================================================== */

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
