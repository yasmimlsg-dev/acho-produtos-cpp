# Sistema de Gerenciamento de Produtos

Projeto acadêmico desenvolvido para a disciplina de **Estrutura de Dados**, com o objetivo de aplicar conceitos de organização de dados, algoritmos de ordenação, busca binária e persistência de informações.

## Sobre o projeto

O Sistema de Gerenciamento de Produtos é uma aplicação de console desenvolvida em linguagem C para realizar o gerenciamento de registros de produtos.

O sistema permite incluir, alterar, excluir, consultar e listar produtos, utilizando o SKU como identificador único de cada registro.

Os dados são armazenados em um arquivo de texto (`.txt`), garantindo sua persistência mesmo após o encerramento do programa.

## Funcionalidades

- **Incluir produtos:** cadastrar novos produtos. Os produtos confirmados entram numa fila (FIFO) e são processados na ordem de chegada antes de ir para o catálogo.
- **Alterar produtos:** modificar informações de produtos existentes.
- **Excluir produtos:** remover produtos cadastrados.
- **Consultar produtos:** localizar registros pelo SKU.
- **Listar produtos:** visualizar todos os produtos cadastrados.
- **Calcular preço final:** aplicar descontos percentuais sobre o preço base.
- **Persistência de dados:** salvar e recuperar informações por meio de arquivo de texto.

## Estrutura dos dados

Cada produto possui os seguintes atributos:

| Atributo | Tipo | Descrição |
|---|---|---|
| SKU | int | Identificador único |
| Nome | char[100] | Nome do produto |
| Categoria | char[50] | Categoria do produto |
| Preço base | double | Preço original |
| Desconto | double | Percentual de desconto |
| Estoque | int | Quantidade disponível |

## Conceitos aplicados

- Struct para organização dos registros;
- Vetores estáticos para armazenamento em memória;
- Fila circular (FIFO) com `struct` para os produtos que estão sendo incluídos;
- Modularização com arquivos `.h` e `.c`;
- Manipulação de arquivos em C;
- Algoritmos de ordenação implementados manualmente;
- Busca binária;
- Persistência de dados em arquivos `.txt`.

## Tecnologias utilizadas

- Linguagem C (C99/C11)
- GCC
- Visual Studio Code
- Git e GitHub

## Organização do projeto

```text
acho-produtos-cpp/
│
├── main.c
│
├── include/
│   ├── produto.h
│   ├── arquivos.h
│   ├── ordenacao.h
│   ├── busca.h
│   └── fila.h
│
├── src/
│   ├── produto.c
│   ├── arquivos.c
│   ├── ordenacao.c
│   ├── busca.c
│   └── fila.c
│
├── tests/
│   ├── teste_fila.c
│   ├── teste_modulo1.c
│   ├── teste_modulo2.c
│   ├── teste_modulo3.c
│   ├── teste_modulo4.c
│   ├── teste_modulo5.c
│   └── teste_regressao.sh
│
└── dados/
    └── produtos.txt
```

## Como executar

### Pré-requisitos

Ter o compilador GCC instalado.

### 1. Clonar o repositório

```bash
git clone https://github.com/yasmimlsg-dev/acho-produtos-cpp.git
```

### 2. Acessar a pasta

```bash
cd acho-produtos-cpp
```

### 3. Compilar o projeto

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic main.c src/*.c -o sistema
```

### 4. Executar

Linux:

```bash
./sistema
```

Windows:

```bash
sistema.exe
```

**Observação:** execute o programa a partir da pasta raiz para que o caminho do arquivo de armazenamento seja localizado corretamente.

### 5. Executar testes do Módulo 1 (Estrutura e Persistência)

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -Werror tests/teste_modulo1.c src/ordenacao.c src/busca.c src/arquivos.c src/produto.c src/fila.c -o teste_modulo1
./teste_modulo1
```

Testa a gravação segura, a recarga, o relatório de linhas inválidas e o cálculo do preço final. Usa somente arquivos temporários em `tests/` e não toca em `dados/produtos.txt`.

### 5.1 Executar testes da fila de inclusão

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -Werror tests/teste_fila.c src/fila.c -o teste_fila
./teste_fila
```

Testa a ordem de chegada (quem entra primeiro sai primeiro), a busca de SKU dentro da fila e a fila circular cheia dando a volta no vetor.

### 6. Executar testes do Módulo 2 (Ordenação e Busca Binária)

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -Werror tests/teste_modulo2.c src/ordenacao.c src/busca.c src/arquivos.c src/produto.c src/fila.c -o teste_modulo2
./teste_modulo2
```

### 7. Executar testes do Módulo 5 (Interface e Listagem)

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -Werror tests/teste_modulo5.c src/ordenacao.c src/busca.c src/arquivos.c src/produto.c src/fila.c -o teste_modulo5
./teste_modulo5
```

O teste mostra a listagem tabular (lista vazia, produtos fora de ordem e os produtos de `dados/produtos.txt`) e apenas lê o arquivo, sem alterá-lo.

### 8. Testes interativos dos Módulos 3 e 4 (Cadastro, Edição e Exclusão)

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic tests/teste_modulo3.c src/*.c -o teste_modulo3
./teste_modulo3
gcc -std=c11 -Wall -Wextra -Wpedantic tests/teste_modulo4.c src/*.c -o teste_modulo4
./teste_modulo4
```

Esses testes pedem dados pelo teclado e gravam em `dados/produtos.txt`. Faça uma cópia do arquivo antes, ou use o teste de regressão abaixo.

### 9. Teste de regressão (Linux, macOS ou Git Bash)

Depois de compilar o `sistema` (passo 3):

```bash
bash tests/teste_regressao.sh
```

Executa o sistema em pastas temporárias, com uma cópia dos dados, e verifica: fila processando os produtos na ordem de chegada e catálogo gravado em ordem de SKU, SKU repetido (no catálogo ou na fila) ou negativo recusado, preço com mais de duas casas recusado, `;` recusado em nome e categoria, entrada não numérica sem deslocar os campos, falha de gravação sem mensagem de sucesso e sem perda do arquivo, linhas inválidas preservadas em `.bak` e, no Linux, falha na troca do `.tmp` pelo arquivo sem perder o original.

## Regras de negócio

- Todo produto deve possuir um SKU inteiro positivo e exclusivo.
- O SKU será utilizado como chave primária.
- Os registros devem permanecer ordenados pelo SKU.
- As consultas devem utilizar busca binária.
- O preço final deve ser calculado a partir do preço base e do percentual de desconto.
- O preço base original deve ser preservado.
- Os dados devem ser atualizados no arquivo após operações confirmadas de inclusão, alteração e exclusão.
- Nome e categoria não podem ser vazios nem conter `;` (o separador do arquivo).
- Preço base maior que zero, desconto de 0 a 100 e estoque maior ou igual a zero.
- Preço e desconto com no máximo duas casas decimais, porque o arquivo guarda os valores com duas casas (um preço de 0.004 viraria 0.00).
- Na inclusão, um SKU que já está na fila também conta como repetido.
- No cálculo do preço final, um desconto negativo vale 0 e um acima de 100 vale 100; o preço base nunca é alterado.

## Segurança dos dados

- **Gravação:** os produtos são gravados primeiro em `dados/produtos.txt.tmp`; só depois de a gravação terminar sem erro ele substitui o arquivo original (`rename` no Linux, `MoveFileEx` no Windows; nenhum dos dois apaga o original antes). Se algo falhar (disco cheio, pasta sem permissão), o arquivo original fica intacto e o sistema informa a falha. Na alteração e na exclusão, a operação é desfeita na memória; na inclusão, os produtos voltam para a fila e são gravados na próxima vez que a opção 1 for escolhida. Ao sair com produtos ainda na fila, o sistema avisa antes.
- **Leitura:** linhas inválidas, com SKU repetido ou acima do limite de 100 produtos são ignoradas e contadas. Nesse caso o sistema avisa e guarda uma cópia do arquivo original em `dados/produtos.txt.bak`, para que nada se perca na próxima gravação.
- Abrir o sistema não regrava o arquivo: a ordenação por SKU é feita só na memória.

## Objetivo acadêmico

O projeto busca integrar os conhecimentos de Estrutura de Dados por meio do desenvolvimento de um sistema de cadastro modular, trabalhando manipulação de registros, organização de vetores, algoritmos de ordenação e busca e armazenamento persistente de informações.

---

**Projeto acadêmico — Disciplina de Estrutura de Dados**

**Linguagem:** C (C99/C11)
