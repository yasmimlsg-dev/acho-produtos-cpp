#include <iostream>
#include "include/produto.h"
#include "include/arquivos.h"

int main() {
    // Testa leitura do arquivo base
    std::vector<Produto> lista = carregarProdutos("dados/produtos.txt");
    std::cout << "Produtos carregados: " << lista.size() << "\n";

    // 2. Testa inserção manual e gravação
    lista.push_back({160, "Webcam Full HD", "Informatica", 199.90, 10.0, 14});
    
    if (salvarProdutos("dados/produtos.txt", lista)) {
        std::cout << "Arquivo atualizado com sucesso!\n";
    }

    return 0;
}