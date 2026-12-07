#include "../include/produto.h"

// Regras da aplicação do desconto
double calcularPrecoFinal(double precoBase, double desconto) {
    if (precoBase < 0.0) {
        return 0.0;
    }

    if (desconto < 0.0) {
        desconto = 0.0;
    } else if (desconto > 100.0) {
        desconto = 100.0;
    }

    double valorDesconto = precoBase * desconto / 100.0;

    return precoBase - valorDesconto;
}
