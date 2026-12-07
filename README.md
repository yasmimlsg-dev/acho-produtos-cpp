# Sistema de Gerenciamento de Produtos

Projeto acadêmico desenvolvido para a disciplina de **Estrutura de Dados**, com o objetivo de aplicar conceitos de organização de dados, algoritmos de ordenação, busca binária e persistência de informações.

## Sobre o projeto

O Sistema de Gerenciamento de Produtos é uma aplicação de console desenvolvida em linguagem C para realizar o gerenciamento de registros de produtos.

O sistema permite incluir, alterar, excluir, consultar e listar produtos, utilizando o SKU como identificador único de cada registro.

Os dados são armazenados em um arquivo de texto (`.txt`), garantindo sua persistência mesmo após o encerramento do programa.

## Funcionalidades

- **Incluir produtos:** cadastrar novos produtos.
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
│   └── crud.h
│
├── src/
│   ├── produto.c
│   ├── arquivos.c
│   ├── ordenacao.c
│   ├── busca.c
│   └── crud.c
│
├── tests/
│   ├── teste_modulo2.c
│   ├── teste_modulo3.c
│   └── teste_modulo5.c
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
gcc -std=c11 -Wall -Wextra main.c src/*.c -o sistema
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

### 5. Executar testes do Módulo 2 (Ordenação e Busca Binária)

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -Werror tests/teste_modulo2.c src/ordenacao.c src/busca.c src/arquivos.c src/produto.c -o teste_modulo2
./teste_modulo2
```

### 6. Executar testes do Módulo 5 (Interface e Listagem)

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -Werror tests/teste_modulo5.c src/ordenacao.c src/busca.c src/arquivos.c src/produto.c -o teste_modulo5
./teste_modulo5
```

O teste mostra a listagem tabular (lista vazia, produtos fora de ordem e os produtos de `dados/produtos.txt`) e apenas lê o arquivo, sem alterá-lo.

## Regras de negócio

- Todo produto deve possuir um SKU inteiro positivo e exclusivo.
- O SKU será utilizado como chave primária.
- Os registros devem permanecer ordenados pelo SKU.
- As consultas devem utilizar busca binária.
- O preço final deve ser calculado a partir do preço base e do percentual de desconto.
- O preço base original deve ser preservado.
- Os dados devem ser atualizados no arquivo após operações confirmadas de inclusão, alteração e exclusão.

## Objetivo acadêmico

O projeto busca integrar os conhecimentos de Estrutura de Dados por meio do desenvolvimento de um sistema de cadastro modular, trabalhando manipulação de registros, organização de vetores, algoritmos de ordenação e busca e armazenamento persistente de informações.

---

**Projeto acadêmico — Disciplina de Estrutura de Dados**

**Linguagem:** C (C99/C11)
