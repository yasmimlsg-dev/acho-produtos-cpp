/*
 * Testes do Módulo 1 (leitura e gravação do arquivo).
 *
 * Tudo aqui usa arquivos temporários dentro de tests/. O dados/produtos.txt
 * não é usado, então pode rodar à vontade.
 */

/* sem isso, compilando com -DNDEBUG os assert não rodam */
#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>

#ifdef _WIN32
#include <direct.h>
#define criarPasta(caminho) _mkdir(caminho)
#define removerPasta(caminho) _rmdir(caminho)
#else
#include <sys/stat.h>
#include <unistd.h>
#define criarPasta(caminho) mkdir((caminho), 0700)
#define removerPasta(caminho) rmdir(caminho)
#endif

#include "../include/produto.h"
#include "../include/arquivos.h"

#define ARQ_TESTE     "tests/tmp_teste_modulo1.txt"
#define ARQ_TESTE_TMP "tests/tmp_teste_modulo1.txt.tmp"
#define ARQ_TESTE_BAK "tests/tmp_teste_modulo1.txt.bak"
#define TAM_CONTEUDO  4096

static void escreverArquivo(const char *caminho, const char *conteudo) {
    FILE *arquivo = fopen(caminho, "wb");
    assert(arquivo != NULL);
    size_t tamanho = strlen(conteudo);
    size_t gravados = fwrite(conteudo, 1, tamanho, arquivo);
    int fechou = fclose(arquivo);
    assert(gravados == tamanho);
    assert(fechou == 0);
}

/* Lê o arquivo inteiro para comparar o conteúdo. Retorna 0 se ele não existir. */
static int lerArquivo(const char *caminho, char destino[], size_t capacidade) {
    FILE *arquivo = fopen(caminho, "rb");
    if (arquivo == NULL) {
        return 0;
    }
    size_t lidos = fread(destino, 1, capacidade - 1, arquivo);
    destino[lidos] = '\0';
    fclose(arquivo);
    return 1;
}

static void limparArquivos(void) {
    remove(ARQ_TESTE);
    remove(ARQ_TESTE_TMP);
    remove(ARQ_TESTE_BAK);
}

static Produto criarProduto(int sku, const char *nome, double preco) {
    Produto p;
    memset(&p, 0, sizeof p);
    p.sku = sku;
    snprintf(p.nome, sizeof(p.nome), "%s", nome);
    snprintf(p.categoria, sizeof(p.categoria), "%s", "Teste");
    p.precoBase = preco;
    p.desconto = 10.0;
    p.estoque = 3;
    return p;
}

/* Se a gravação falhar, o arquivo que já existia tem que continuar igual. */
static void testarFalhaDeGravacaoPreservaOriginal(void) {
    char antes[TAM_CONTEUDO];
    char depois[TAM_CONTEUDO];
    Produto lista[2];
    int resultado;

    limparArquivos();
    escreverArquivo(ARQ_TESTE, "101;Original;Teste;10.00;0.00;1\n");
    lerArquivo(ARQ_TESTE, antes, sizeof antes);

    /* Truque para forçar um erro: criamos uma pasta com o nome do .tmp.
       Assim o programa não consegue criar o arquivo temporário. */
    resultado = criarPasta(ARQ_TESTE_TMP);
    assert(resultado == 0);

    lista[0] = criarProduto(200, "Novo", 50.0);
    lista[1] = criarProduto(300, "Outro", 60.0);
    resultado = salvarProdutos(lista, 2);
    removerPasta(ARQ_TESTE_TMP);

    assert(resultado == 0);
    assert(lerArquivo(ARQ_TESTE, depois, sizeof depois) == 1);
    assert(strcmp(antes, depois) == 0);

    /* Pasta que não existe: tem que devolver erro, sem travar. */
    resultado = definirCaminhoArquivo("tests/pasta_que_nao_existe/produtos.txt");
    assert(resultado == 1);
    resultado = salvarProdutos(lista, 2);
    assert(resultado == 0);
    definirCaminhoArquivo(ARQ_TESTE);

    printf("[OK] testarFalhaDeGravacaoPreservaOriginal\n");
}

/* Quando a gravação dá certo, o arquivo novo entra no lugar e o .tmp some. */
static void testarGravacaoERecarga(void) {
    Produto lista[2];
    Produto recarregados[MAX_PRODUTOS];
    char conteudo[TAM_CONTEUDO];
    int resultado;

    limparArquivos();
    lista[0] = criarProduto(10, "Primeiro", 1.5);
    lista[1] = criarProduto(20, "Segundo com espacos", 2.25);

    resultado = salvarProdutos(lista, 2);
    assert(resultado == 1);
    assert(lerArquivo(ARQ_TESTE_TMP, conteudo, sizeof conteudo) == 0);
    assert(lerArquivo(ARQ_TESTE, conteudo, sizeof conteudo) == 1);
    assert(strstr(conteudo, "20;Segundo com espacos;Teste;2.25;10.00;3\n") != NULL);

    int quantidade = carregarProdutos(recarregados);
    assert(quantidade == 2);
    assert(recarregados[1].sku == 20);
    assert(strcmp(recarregados[1].nome, "Segundo com espacos") == 0);

    /* Excluir o último produto deixa a lista vazia, e isso também tem que salvar. */
    resultado = salvarProdutos(NULL, 0);
    assert(resultado == 1);
    quantidade = carregarProdutos(recarregados);
    assert(quantidade == 0);

    printf("[OK] testarGravacaoERecarga\n");
}

/* Linhas com problema são puladas, contadas e o original vai para o .bak. */
static void testarCargaComLinhasInvalidas(void) {
    Produto lista[MAX_PRODUTOS];
    char backup[TAM_CONTEUDO];
    int ignorados = -1;
    int backupCriado = -1;
    const char *conteudo =
        "105;Cadeira;Moveis;1200.00;20.00;5\n"
        "101;Fone;Eletronicos;200.00;10.00;15\r\n"     /* CRLF do Windows: válido   */
        "\n"                                          /* em branco: só ignorada    */
        "102;Teclado;Informatica;150,00;5.00;20\n"    /* vírgula no preço          */
        "103;Mouse;Informatica;90.00;0.00;30abc\n"    /* lixo depois do estoque    */
        "-7;Negativo;Teste;10.00;0.00;1\n"            /* SKU negativo              */
        "104;Monitor;Eletronicos;850.00;150.00;8\n"   /* desconto acima de 100     */
        "106;Mesa;Moveis;0.00;0.00;2\n"               /* preço zero                */
        "107;Cabo;Acessorios;10.00;0.00;-1\n"         /* estoque negativo          */
        "101;Fone Duplicado;Eletronicos;1.00;0.00;1\n"/* SKU repetido              */
        "108;Sem campos\n";                           /* campos faltando           */

    limparArquivos();
    escreverArquivo(ARQ_TESTE, conteudo);

    int quantidade = carregarProdutosComRelatorio(lista, &ignorados, &backupCriado);
    assert(quantidade == 2);
    assert(lista[0].sku == 105 && lista[1].sku == 101);
    assert(strcmp(lista[1].nome, "Fone") == 0);
    assert(ignorados == 8);
    assert(backupCriado == 1);
    assert(lerArquivo(ARQ_TESTE_BAK, backup, sizeof backup) == 1);
    assert(strcmp(backup, conteudo) == 0);

    /* Arquivo sem problema nenhum: não pula linha e não cria .bak. */
    limparArquivos();
    escreverArquivo(ARQ_TESTE, "101;Fone;Eletronicos;200.00;10.00;15\n");
    quantidade = carregarProdutosComRelatorio(lista, &ignorados, &backupCriado);
    assert(quantidade == 1 && ignorados == 0 && backupCriado == 0);
    assert(lerArquivo(ARQ_TESTE_BAK, backup, sizeof backup) == 0);

    /* Sem arquivo (primeira vez que o sistema roda): lista vazia, sem erro. */
    limparArquivos();
    quantidade = carregarProdutosComRelatorio(lista, &ignorados, &backupCriado);
    assert(quantidade == 0 && ignorados == 0);

    printf("[OK] testarCargaComLinhasInvalidas\n");
}

/* Se a troca do .tmp pelo arquivo falhar, nada pode ser apagado.
   Aqui o "arquivo" de destino e uma pasta, entao a troca sempre falha
   (no Linux e no Windows). A pasta e o que tem dentro dela tem que
   continuar la, e o .tmp nao pode sobrar. */
#define PASTA_DESTINO     "tests/tmp_pasta_destino"
#define PASTA_DESTINO_TMP "tests/tmp_pasta_destino.tmp"
#define ARQ_DENTRO_PASTA  "tests/tmp_pasta_destino/dentro.txt"

static void testarFalhaNaTrocaDoArquivo(void) {
    char conteudo[TAM_CONTEUDO];
    Produto lista[1];
    int resultado;

    resultado = criarPasta(PASTA_DESTINO);
    assert(resultado == 0);
    escreverArquivo(ARQ_DENTRO_PASTA, "nao pode sumir\n");

    resultado = definirCaminhoArquivo(PASTA_DESTINO);
    assert(resultado == 1);

    lista[0] = criarProduto(10, "Qualquer", 5.0);
    resultado = salvarProdutos(lista, 1);
    assert(resultado == 0);

    assert(lerArquivo(PASTA_DESTINO_TMP, conteudo, sizeof conteudo) == 0);
    assert(lerArquivo(ARQ_DENTRO_PASTA, conteudo, sizeof conteudo) == 1);
    assert(strcmp(conteudo, "nao pode sumir\n") == 0);

    remove(ARQ_DENTRO_PASTA);
    removerPasta(PASTA_DESTINO);
    definirCaminhoArquivo(ARQ_TESTE);

    printf("[OK] testarFalhaNaTrocaDoArquivo\n");
}

/* O arquivo guarda o preco com 2 casas. Um preco como 0.004 viraria 0.00
   ao salvar, entao ja e recusado na leitura. 0.01 e o menor preco valido. */
static void testarPrecoMinimo(void) {
    Produto lista[MAX_PRODUTOS];
    int ignorados;
    int copia;

    limparArquivos();
    escreverArquivo(ARQ_TESTE,
        "1;Centavo;Teste;0.01;0.00;1\n"
        "2;Quase nada;Teste;0.004;0.00;1\n");

    int quantidade = carregarProdutosComRelatorio(lista, &ignorados, &copia);
    assert(quantidade == 1 && lista[0].sku == 1);
    assert(ignorados == 1);

    printf("[OK] testarPrecoMinimo\n");
}

/* Desconto fora de 0 a 100 é ajustado e preço inválido dá 0. */
static void testarCalculoPrecoFinal(void) {
    assert(calcularPrecoFinal(200.0, 10.0) > 179.999 && calcularPrecoFinal(200.0, 10.0) < 180.001);
    assert(calcularPrecoFinal(100.0, -15.0) == 100.0);
    assert(calcularPrecoFinal(100.0, 150.0) == 0.0);
    assert(calcularPrecoFinal(-50.0, 10.0) == 0.0);
    printf("[OK] testarCalculoPrecoFinal\n");
}

int main(void) {
    int resultado = definirCaminhoArquivo(ARQ_TESTE);
    assert(resultado == 1);

    testarFalhaDeGravacaoPreservaOriginal();
    testarGravacaoERecarga();
    testarCargaComLinhasInvalidas();
    testarFalhaNaTrocaDoArquivo();
    testarPrecoMinimo();
    testarCalculoPrecoFinal();

    limparArquivos();
    definirCaminhoArquivo(NULL);

    printf("Todos os testes do Modulo 1 passaram com sucesso!\n");
    return 0;
}
