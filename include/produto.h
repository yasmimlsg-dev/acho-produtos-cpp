#ifndef PRODUTO_H
#define PRODUTO_H

#include <string>
#include <vector>

struct Produto {
    int sku;                 // Chave primária única
    std::string nome;
    std::string categoria;
    double precoBase;
    double desconto;         // Percentual (0 a 100)
    int estoque;

    // Calcula o preço com desconto sem alterar o precoBase original
    double calcularPrecoFinal() const {
        return precoBase - (precoBase * (desconto / 100.0));
    }
};


class GerenciadorProdutos {
private:
    std::vector<Produto> produtos;
    std::string caminhoArquivo;

public:
    // Construtor já carrega os dados do arquivo ao iniciar o sistema
    GerenciadorProdutos(const std::string& caminho = "dados/produtos.txt");

    // Métodos que serão implementados pelos outros integrantes da equipe
    void incluirProduto();
    void alterarProduto();
    void excluirProduto();
    void consultarProduto() const;
    void listarProdutos() const;
};

#endif