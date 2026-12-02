#include <stdio.h>

// Define a estrutura com os múltiplos retornos
typedef struct {
    int soma;
    int produto;
} Resultado;

Resultado calcular(int a, int b) {
    Resultado res;
    res.soma = a + b;
    res.produto = a * b;
    return res; // Retorna a estrutura inteira
}

int main() {
    Resultado r = calcular(5, 3);

    printf("Soma: %d\n", r.soma);
    printf("Produto: %d\n", r.produto);

    return 0;
}
