#include "../include/arquivos.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <iomanip>

std::vector<Produto> carregarProdutos(const std::string& caminhoArquivo) {
    std::vector<Produto> lista;
    std::ifstream arquivo(caminhoArquivo);

    // Se o arquivo ainda não existir na primeira execução, retorna lista vazia sem erro
    if (!arquivo.is_open()) {
        return lista;
    }

    std::string linha;
    while (std::getline(arquivo, linha)) {
        if (linha.empty()) continue; // Ignora linhas em branco

        std::stringstream ss(linha);
        std::string campo;
        Produto p;

        try {
            // Lê cada campo separado por ponto e vírgula (;)
            std::getline(ss, campo, ';');
            p.sku = std::stoi(campo);

            std::getline(ss, p.nome, ';');
            std::getline(ss, p.categoria, ';');

            std::getline(ss, campo, ';');
            p.precoBase = std::stod(campo);

            std::getline(ss, campo, ';');
            p.desconto = std::stod(campo);

            std::getline(ss, campo, ';');
            p.estoque = std::stoi(campo);

            lista.push_back(p);
        } catch (...) {
            std::cerr << "Aviso: Linha mal formatada ignorada no arquivo.\n";
        }
    }

    arquivo.close();
    return lista;
}

bool salvarProdutos(const std::string& caminhoArquivo, const std::vector<Produto>& produtos) {
    // Abre em modo de sobrescrita para manter o arquivo sempre sincronizado e ordenado
    std::ofstream arquivo(caminhoArquivo);

    if (!arquivo.is_open()) {
        std::cerr << "Erro: Nao foi possivel abrir o arquivo para gravacao (" << caminhoArquivo << ").\n";
        return false;
    }

    // Garante 2 casas decimais para preços e descontos no arquivo texto
    arquivo << std::fixed << std::setprecision(2);

    for (const auto& p : produtos) {
        arquivo << p.sku << ";"
                << p.nome << ";"
                << p.categoria << ";"
                << p.precoBase << ";"
                << p.desconto << ";"
                << p.estoque << "\n";
    }

    arquivo.close();
    return true;
}