#include "../include/produto.h"

// Regras da aplicação do desconto
double calcularPrecoFinal(double precoBase, double desconto) {

    double valorDesconto = precoBase * desconto / 100.0;

    return precoBase - valorDesconto;
}
