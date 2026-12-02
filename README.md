# 🏷️ Sistema de Gestão de Catálogo de Produtos — Achô

Sistema de console desenvolvido em **C++** como projeto interdisciplinar das disciplinas de **Estrutura de Dados** e **Programação Orientada a Objetos (POO)**. O software aplica os conceitos e a modelagem da entidade **Produto** (originada no Projeto Integrador *Achô*) para gerenciar itens, preços base, descontos percentuais e estoque com persistência local em arquivo de texto (`.txt`).

---

## 📋 Funcionalidades (CRUD)

O sistema opera através de um menu interativo em console com as seguintes operações:

1. **Incluir Produto:** Cadastra um novo item validando a unicidade do `SKU` (chave primária) via busca binária, solicita confirmação (`S/N`), insere em memória, ordena os registros e atualiza o arquivo `.txt`.
2. **Alterar Produto:** Localiza o registro pelo `SKU` via busca binária, permite atualizar seus atributos (nome, categoria, preço base, desconto e estoque), exige confirmação (`S/N`), reordena e salva no arquivo.
3. **Excluir Produto:** Localiza o registro pelo `SKU`, solicita confirmação explícita (`S/N`), remove da memória e atualiza o arquivo `.txt`.
4. **Consultar Produto:** Utiliza **Busca Binária** para localizar um produto pelo `SKU` e exibe todos os seus dados, incluindo o cálculo dinâmico do **Preço Final** com desconto (preservando o `precoBase` original).
5. **Listar Produtos:** Exibe todos os registros armazenados em formato tabular organizado e ordenados crescentemente pelo `SKU`.
6. **Encerrar Sistema:** Finaliza a execução de forma segura mantendo a integridade dos dados gravados.

---

## 🧠 Conceitos de Estrutura de Dados e POO Aplicados

* **Struct (`Produto`):** Armazenamento dos registros em memória (`sku`, `nome`, `categoria`, `precoBase`, `desconto`, `estoque`).
* **Programação Orientada a Objetos (`GerenciadorProdutos`):** Encapsulamento do vetor de produtos e das regras de negócio em uma classe gerenciadora.
* **Ordenação Manual:** Implementação própria de algoritmo de ordenação (**Insertion Sort** / **Quick Sort**) pelo campo `sku` (sem uso de `std::sort`), executada após inclusões e alterações.
* **Busca Binária Manual:** Implementação própria da busca binária sobre o vetor ordenado pelo `sku` (sem uso de `std::binary_search`).
* **Persistência em Arquivo Texto (`.txt`):** Leitura automática ao iniciar o sistema e gravação imediata após modificações em `dados/produtos.txt`, utilizando `;` como delimitador de campos.

---

## 📁 Estrutura do Projeto

```text
ACHO_PRODUTOS/
├── main.cpp              # Menu principal (opções 1 a 6) e controle de fluxo
├── include/
│   ├── produto.h         # Definição da struct Produto e da classe GerenciadorProdutos
│   ├── ordenacao.h       # Assinatura da função de ordenação manual
│   ├── busca.h           # Assinatura da função de busca binária manual
│   └── arquivos.h        # Assinaturas de leitura e gravação no arquivo .txt
├── src/
│   ├── produto.cpp       # Implementação das operações de CRUD e listagem formatada
│   ├── ordenacao.cpp     # Implementação do algoritmo de ordenação pelo campo sku
│   ├── busca.cpp         # Implementação da busca binária sobre o vetor ordenado
│   └── arquivos.cpp      # Manipulação de leitura/escrita em dados/produtos.txt
└── dados/
    └── produtos.txt      # Base de dados textual com registros de demonstração
```

### Formato do Arquivo `dados/produtos.txt`
Cada linha representa um produto com campos separados por ponto e vírgula (`;`):
```text
sku;nome;categoria;precoBase;desconto;estoque
101;Fone Bluetooth Studio;Eletronicos;399.90;35.0;15
105;Cafeteira Compacta;Casa;249.90;24.0;8
```

---

## 🚀 Como Compilar e Executar

### Pré-requisitos
* Compilador C++ com suporte a C++17 ou superior (`g++`, `clang++` ou MinGW no Windows).

### Compilação via Terminal
Na raiz do projeto, execute:

```bash
g++ -std=c++17 -Iinclude main.cpp src/*.cpp -o acho_produtos
```

### Execução
* **Linux / macOS:**
  ```bash
  ./acho_produtos
  ```
* **Windows (CMD / PowerShell):**
  ```cmd
  acho_produtos.exe
  ```

> **Nota:** Certifique-se de executar o binário a partir da pasta raiz do projeto para que o caminho relativo `dados/produtos.txt` seja localizado corretamente.

---

## 👥 Equipe e Módulos de Desenvolvimento

| Módulo | Responsabilidade | Integrante |
| :--- | :--- | :--- |
| **Módulo 1** | Estrutura de Dados (`struct`) e Persistência (`.txt`) |
| **Módulo 2** | Algoritmos de Ordenação e Busca Binária |
| **Módulo 3** | CRUD — Inclusão e Consulta de Produtos |
| **Módulo 4** | CRUD — Alteração e Exclusão de Produtos |
| **Módulo 5** | Interface Principal (Menu), Listagem e Integração |

---

## 📄 Licença
Projeto desenvolvido exclusivamente para fins acadêmicos nas disciplinas de **Estrutura de Dados** e **Programação Orientada a Objetos**.
