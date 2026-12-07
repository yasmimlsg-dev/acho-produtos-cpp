#!/usr/bin/env bash
# Roda o sistema de verdade, digitando as respostas automaticamente, para
# conferir que os problemas encontrados na revisão não voltaram.
#
# Cada teste roda numa pasta temporária com uma cópia do dados/produtos.txt,
# então o arquivo do projeto não é alterado.
#
# Uso (a partir da raiz do projeto, em Linux/macOS/Git Bash):
#   gcc -std=c11 -Wall -Wextra -Wpedantic main.c src/*.c -o sistema
#   bash tests/teste_regressao.sh

set -u

RAIZ="$(cd "$(dirname "$0")/.." && pwd)"
SISTEMA="$RAIZ/sistema"
DADOS="$RAIZ/dados/produtos.txt"
FALHAS=0

if [ ! -x "$SISTEMA" ]; then
    echo "Compile antes: gcc -std=c11 -Wall -Wextra -Wpedantic main.c src/*.c -o sistema"
    exit 1
fi

CHECKSUM_ANTES="$(cksum < "$DADOS")"
TEMP="$(mktemp -d)"
trap 'rm -rf "$TEMP"' EXIT

ok()    { echo "[OK]    $1"; }
falha() { echo "[FALHA] $1"; FALHAS=$((FALHAS + 1)); }

# Cria uma pasta temporária com uma cópia dos produtos de demonstração.
nova_pasta() {
    local pasta="$TEMP/$1"
    mkdir -p "$pasta/dados"
    cp "$DADOS" "$pasta/dados/produtos.txt"
    echo "$pasta"
}

# Roda o sistema dentro da pasta, "digitando" o texto passado.
executar() {
    (cd "$1" && printf '%b' "$2" | "$SISTEMA" 2>&1)
}

# Tenta cadastrar com SKU repetido, SKU negativo e ';' no nome e na categoria.
# O sistema tem que recusar e pedir de novo.
P="$(nova_pasta validacao)"
SAIDA="$(executar "$P" '1\n101\n-7\n300\nNome;com\nNome ok\nCat;x\nCat\n10\n0\n1\nS\nN\n6\n')"
echo "$SAIDA" | grep -q "SKU 101 ja cadastrado" && ok "SKU repetido recusado" || falha "SKU repetido aceito"
echo "$SAIDA" | grep -q "Informe um SKU inteiro maior que zero" && ok "SKU negativo recusado" || falha "SKU negativo aceito"
echo "$SAIDA" | grep -q "Nome nao pode conter ';'" && ok "';' no nome recusado" || falha "';' no nome aceito"
if grep -q '^300;Nome ok;Cat;10.00;0.00;1$' "$P/dados/produtos.txt" \
   && [ "$(grep -c '^101;' "$P/dados/produtos.txt")" = 1 ] \
   && ! grep -q '^-7;' "$P/dados/produtos.txt"; then
    ok "arquivo gravado só com o produto válido"
else
    falha "arquivo gravado com dados inválidos"
fi

# Digita letras onde era para ser número. Com o scanf antigo, isso
# bagunçava todos os campos seguintes.
P="$(nova_pasta entrada)"
SAIDA="$(executar "$P" '1\nabc\n400\nCaneta\nPapelaria\nabc\n2.50\nxyz\n5\n7abc\n7\nS\nN\n6\n')"
if grep -q '^400;Caneta;Papelaria;2.50;5.00;7$' "$P/dados/produtos.txt"; then
    ok "entrada 'abc' pede o valor de novo, sem lixo nos campos"
else
    falha "entrada não numérica corrompeu o cadastro"
fi

# Sem a pasta dados/ não tem como salvar. O sistema não pode dizer "sucesso"
# e o produto volta para a fila. Ao sair, avisa que tem produto pendente.
P="$TEMP/sem_pasta_dados"
mkdir -p "$P"
SAIDA="$(executar "$P" '1\n500\nLapis\nPapelaria\n1\n0\n1\nS\nN\n5\n6\n6\n')"
echo "$SAIDA" | grep -q "cadastrado(s) com sucesso" && falha "sucesso exibido sem salvar" \
    || ok "sucesso não exibido quando a gravação falha"
echo "$SAIDA" | grep -q "1 produto(s) voltaram para a fila" && ok "produto voltou para a fila" \
    || falha "produto não voltou para a fila"
echo "$SAIDA" | grep -q "na fila ainda não foram salvos" && ok "aviso de pendente ao sair" \
    || falha "saiu sem avisar do produto pendente"

# Fila: cadastra 300 e depois 200. A fila processa na ordem de chegada
# (300 antes de 200) e o catálogo fica em ordem de SKU (200 antes de 300).
# No meio, tenta repetir o 300 (que ainda está na fila) e o 101 (catálogo).
# O preço 0.004 tem que ser recusado e o 0.01 aceito.
P="$(nova_pasta fila)"
SAIDA="$(executar "$P" '1\n300\nCaneta\nPapelaria\n0.004\n0.01\n0\n5\nS\nS\n300\n101\n200\nLapis\nPapelaria\n1.50\n10\n3\nS\nN\n6\n')"
echo "$SAIDA" | grep -q "SKU 300 ja esta na fila" && ok "SKU repetido na fila recusado" \
    || falha "SKU repetido na fila aceito"
echo "$SAIDA" | grep -q "SKU 101 ja cadastrado" && ok "SKU repetido do catálogo recusado" \
    || falha "SKU repetido do catálogo aceito"
echo "$SAIDA" | grep -q "Use no maximo duas casas decimais" && ok "preço 0.004 recusado" \
    || falha "preço 0.004 aceito"
ORDEM_FILA="$(echo "$SAIDA" | grep "Saiu da fila" | grep -o 'SKU [0-9]*' | tr '\n' ' ')"
[ "$ORDEM_FILA" = "SKU 300 SKU 200 " ] && ok "fila processou 300 antes de 200" \
    || falha "ordem da fila errada: $ORDEM_FILA"
ORDEM_ARQUIVO="$(cut -d';' -f1 "$P/dados/produtos.txt" | tail -2 | tr '\n' ' ')"
[ "$ORDEM_ARQUIVO" = "200 300 " ] && ok "catálogo gravado com 200 antes de 300" \
    || falha "ordem do catálogo errada: $ORDEM_ARQUIVO"
# reinicia o sistema e consulta os dois pela busca binária
SAIDA="$(executar "$P" '4\n200\n4\n300\n6\n')"
if echo "$SAIDA" | grep -q "Nome: Lapis" && echo "$SAIDA" | grep -q "Nome: Caneta" \
   && echo "$SAIDA" | grep -q "Preco base: 0.01"; then
    ok "200 e 300 encontrados depois de reiniciar (preço 0.01 mantido)"
else
    falha "produtos não encontrados depois de reiniciar"
fi

# Arquivo com uma linha errada (vírgula no preço) e fora de ordem.
# A linha não pode sumir sem aviso, e só abrir o sistema não pode mudar o arquivo.
P="$(nova_pasta carga_parcial)"
printf '105;Cadeira Gamer;Moveis;1200.00;20.00;5\n101;Fone;Eletronicos;200.00;10.00;15\n102;Teclado;Informatica;150,00;5.00;20\n' \
    > "$P/dados/produtos.txt"
ORIGINAL="$(cat "$P/dados/produtos.txt")"
SAIDA="$(executar "$P" '6\n')"
echo "$SAIDA" | grep -q "1 linha(s)" && ok "aviso de linha ignorada exibido" || falha "linha ignorada sem aviso"
[ "$(cat "$P/dados/produtos.txt.bak" 2>/dev/null)" = "$ORIGINAL" ] && ok "cópia .bak criada" || falha ".bak não criado"
[ "$(cat "$P/dados/produtos.txt")" = "$ORIGINAL" ] && ok "arquivo não regravado na abertura" \
    || falha "arquivo alterado só por abrir o sistema"

# Simula disco cheio (ulimit -f 0) durante uma exclusão.
# Antes, isso deixava o arquivo vazio e todos os produtos eram perdidos.
P="$(nova_pasta falha_escrita)"
SAIDA="$( (cd "$P" && trap '' XFSZ && ulimit -f 0 && printf '3\n102\nS\n6\n' | "$SISTEMA" 2>&1) )"
echo "$SAIDA" | grep -q "Falha ao salvar" && ok "falha de gravação informada" || falha "falha de gravação não informada"
cmp -s "$P/dados/produtos.txt" "$DADOS" && ok "arquivo original intacto após falha" \
    || falha "arquivo original danificado após falha"

# Falha na troca do .tmp pelo arquivo. Uma biblioteca de teste faz o
# rename() falhar (só funciona no Linux, com gcc). Antes, o programa
# apagava o arquivo original antes de tentar de novo.
if [ "$(uname -s)" = "Linux" ] && command -v gcc > /dev/null; then
    cat > "$TEMP/falha_rename.c" <<'FIM'
#define _GNU_SOURCE
#include <dlfcn.h>
#include <errno.h>
#include <stdlib.h>
/* falha nas primeiras FALHAS_RENAME chamadas (sem a variável: sempre) */
int rename(const char *a, const char *b) {
    static int chamadas = 0;
    const char *env = getenv("FALHAS_RENAME");
    int falhas = env ? atoi(env) : -1;
    chamadas++;
    if (falhas < 0 || chamadas <= falhas) {
        errno = EACCES;
        return -1;
    }
    int (*real)(const char *, const char *) =
        (int (*)(const char *, const char *))dlsym(RTLD_NEXT, "rename");
    return real(a, b);
}
FIM
    gcc -shared -fPIC "$TEMP/falha_rename.c" -o "$TEMP/falha_rename.so" -ldl
    export ASAN_OPTIONS=verify_asan_link_order=0

    P="$(nova_pasta falha_troca)"
    SAIDA="$( (cd "$P" && printf '1\n300\nCaneta\nPapelaria\n2.00\n0\n1\nS\nN\n6\n6\n' \
               | LD_PRELOAD="$TEMP/falha_rename.so" "$SISTEMA" 2>&1) )"
    cmp -s "$P/dados/produtos.txt" "$DADOS" && ok "troca falhou e o original ficou idêntico" \
        || falha "original alterado quando a troca falhou"
    [ ! -e "$P/dados/produtos.txt.tmp" ] && ok ".tmp removido depois da falha" || falha ".tmp sobrou"
    echo "$SAIDA" | grep -q "cadastrado(s) com sucesso" && falha "sucesso exibido com a troca falhando" \
        || ok "sucesso não exibido com a troca falhando"

    # falha só na primeira vez: a nova tentativa (opção 1 de novo) tem que salvar
    P="$(nova_pasta nova_tentativa)"
    (cd "$P" && printf '1\n300\nCaneta\nPapelaria\n2.00\n0\n1\nS\nS\n200\nLapis\nPapelaria\n1.00\n0\n1\nS\nN\n1\nN\n6\n' \
        | FALHAS_RENAME=1 LD_PRELOAD="$TEMP/falha_rename.so" "$SISTEMA" > /dev/null 2>&1)
    ORDEM_ARQUIVO="$(cut -d';' -f1 "$P/dados/produtos.txt" | tail -2 | tr '\n' ' ')"
    [ "$ORDEM_ARQUIVO" = "200 300 " ] && ok "nova tentativa salvou os produtos da fila" \
        || falha "nova tentativa não salvou: $ORDEM_ARQUIVO"
else
    echo "[PULADO] falha na troca do arquivo (precisa de Linux e gcc)"
fi

# No final, o arquivo de demonstração tem que estar igualzinho.
[ "$(cksum < "$DADOS")" = "$CHECKSUM_ANTES" ] && ok "dados/produtos.txt não foi alterado" \
    || falha "dados/produtos.txt foi alterado"

echo
if [ "$FALHAS" -eq 0 ]; then
    echo "Todos os testes de regressão passaram."
    exit 0
fi
echo "$FALHAS teste(s) de regressão falharam."
exit 1
