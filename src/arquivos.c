#include <stdio.h>
#include <string.h>

#include "../include/arquivos.h"

#ifdef _WIN32
#include <windows.h>
#endif

#define TAM_LINHA 300

// +8 para caber o ".tmp" ou ".bak" no final
#define TAM_CAMINHO_EXTRA (TAM_CAMINHO_ARQUIVO + 8)

static char caminhoArquivo[TAM_CAMINHO_ARQUIVO] = CAMINHO_ARQUIVO_PADRAO;

int definirCaminhoArquivo(const char *caminho) {
    if (caminho == NULL) {
        caminho = CAMINHO_ARQUIVO_PADRAO;
    }

    if (strlen(caminho) >= TAM_CAMINHO_ARQUIVO) {
        return 0;
    }

    strcpy(caminhoArquivo, caminho);
    return 1;
}

const char *obterCaminhoArquivo(void) {
    return caminhoArquivo;
}

static int linhaVazia(const char *texto) {
    for (int i = 0; texto[i] != '\0'; i++) {
        if (texto[i] != ' ' && texto[i] != '\t') {
            return 0;
        }
    }
    return 1;
}

// Mesmas regras do cadastro (RN01 e RN03)
static int produtoValido(const Produto *p) {
    return p->sku > 0
        && !linhaVazia(p->nome)
        && !linhaVazia(p->categoria)
        && p->precoBase >= 0.01   // com %.2f, menos que isso vira 0.00
        && p->desconto >= 0 && p->desconto <= 100
        && p->estoque >= 0;
}

static int lerProdutoDaLinha(const char linha[], Produto *p) {
    int lidos;
    int posicao = 0;

    // %n guarda onde o sscanf parou, pra saber se sobrou algo na linha
    lidos = sscanf(linha, "%d;%99[^;];%49[^;];%lf;%lf;%d%n",
                   &p->sku, p->nome, p->categoria,
                   &p->precoBase, &p->desconto, &p->estoque,
                   &posicao);

    if (lidos != 6 || linha[posicao] != '\0') {
        return 0;
    }

    return produtoValido(p);
}

static int skuRepetido(const Produto lista[], int quantidade, int sku) {
    for (int i = 0; i < quantidade; i++) {
        if (lista[i].sku == sku) {
            return 1;
        }
    }
    return 0;
}

static int copiarParaBackup(void) {
    char caminhoBak[TAM_CAMINHO_EXTRA];
    snprintf(caminhoBak, sizeof(caminhoBak), "%s.bak", caminhoArquivo);

    FILE *origem = fopen(caminhoArquivo, "rb");
    if (origem == NULL) {
        return 0;
    }

    FILE *destino = fopen(caminhoBak, "wb");
    if (destino == NULL) {
        fclose(origem);
        return 0;
    }

    int c;
    int ok = 1;

    while ((c = fgetc(origem)) != EOF) {
        if (fputc(c, destino) == EOF) {
            ok = 0;
            break;
        }
    }

    fclose(origem);
    if (fclose(destino) != 0) {
        ok = 0;
    }

    return ok;
}

int carregarProdutosComRelatorio(Produto lista[], int *linhasIgnoradas, int *copiaCriada) {
    char linha[TAM_LINHA];
    int quantidade = 0;

    *linhasIgnoradas = 0;
    *copiaCriada = 0;

    if (lista == NULL) {
        return 0;
    }

    FILE *arquivo = fopen(caminhoArquivo, "r");

    // Se o arquivo não existir, inicia vazio.
    if (arquivo == NULL) {
        return 0;
    }

    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        Produto p;

        // linha muito grande: descarta o resto dela
        if (strchr(linha, '\n') == NULL && !feof(arquivo)) {
            int c;
            while ((c = fgetc(arquivo)) != '\n' && c != EOF) { }
            (*linhasIgnoradas)++;
            continue;
        }

        // tira o \n (e o \r quando o arquivo vem do Windows)
        linha[strcspn(linha, "\r\n")] = '\0';

        if (linhaVazia(linha)) {
            continue;
        }

        if (!lerProdutoDaLinha(linha, &p)
            || skuRepetido(lista, quantidade, p.sku)
            || quantidade == MAX_PRODUTOS) {
            (*linhasIgnoradas)++;
            continue;
        }

        lista[quantidade] = p;
        quantidade++;
    }

    fclose(arquivo);

    // guarda o arquivo original, senão as linhas ignoradas
    // se perdem na próxima vez que salvar
    if (*linhasIgnoradas > 0) {
        *copiaCriada = copiarParaBackup();
    }

    return quantidade;
}

int carregarProdutos(Produto lista[]) {
    int ignoradas;
    int copia;
    return carregarProdutosComRelatorio(lista, &ignoradas, &copia);
}

// Troca o arquivo antigo pelo novo sem apagar o antigo antes.
// Se a troca falhar, o antigo continua do jeito que estava.
static int substituirArquivo(const char *novo, const char *destino) {
#ifdef _WIN32
    // no Windows o rename nao substitui um arquivo que ja existe,
    // o MoveFileEx com REPLACE_EXISTING faz isso
    return MoveFileExA(novo, destino,
                       MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
#else
    // no Linux o rename ja substitui o arquivo de uma vez
    return rename(novo, destino) == 0;
#endif
}

int salvarProdutos(const Produto lista[], int quantidade) {
    if (quantidade < 0 || quantidade > MAX_PRODUTOS) {
        return 0;
    }
    if (lista == NULL && quantidade > 0) {
        return 0;
    }

    // Escreve primeiro num .tmp. Só depois que deu tudo certo ele
    // substitui o arquivo de verdade, assim se der erro no meio
    // o produtos.txt antigo não é perdido.
    char caminhoTmp[TAM_CAMINHO_EXTRA];
    snprintf(caminhoTmp, sizeof(caminhoTmp), "%s.tmp", caminhoArquivo);

    FILE *arquivo = fopen(caminhoTmp, "w");
    if (arquivo == NULL) {
        return 0;
    }

    int ok = 1;

    for (int i = 0; i < quantidade; i++) {
        int escrito = fprintf(
            arquivo,
            "%d;%s;%s;%.2f;%.2f;%d\n",
            lista[i].sku,
            lista[i].nome,
            lista[i].categoria,
            lista[i].precoBase,
            lista[i].desconto,
            lista[i].estoque
        );

        if (escrito < 0) {
            ok = 0;
            break;
        }
    }

    // o erro de disco cheio às vezes só aparece no fflush/fclose
    if (fflush(arquivo) != 0) {
        ok = 0;
    }
    if (fclose(arquivo) != 0) {
        ok = 0;
    }

    if (!ok) {
        remove(caminhoTmp);
        return 0;
    }

    if (!substituirArquivo(caminhoTmp, caminhoArquivo)) {
        remove(caminhoTmp);
        return 0;
    }

    return 1;
}
