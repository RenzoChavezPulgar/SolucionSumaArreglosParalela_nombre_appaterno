#include <iostream>
#include <omp.h>
#include <ctime>    // Para time()
#include <cstdlib>  // Para rand() y srand()

#define N 1000
#define chunk 100
#define mostrar 10

void imprimeArreglo(float* d);

int main() {
    std::cout << "Sumando 1000 elementos con valores aleatorios!\n";

    float a[N], b[N], c[N];
    int i;
    int pedazos = chunk;

    // 1. Semilla para números aleatorios
    srand(static_cast<unsigned>(time(0)));

    // 2. Inicialización con valores aleatorios
    for (i = 0; i < N; i++) {
        a[i] = static_cast<float>(rand() % 1000) / 10.0f; // 0.0 a 99.9
        b[i] = static_cast<float>(rand() % 1000) / 10.0f;
    }

    // 3. Suma en paralelo
#pragma omp parallel for \
    shared(a, b, c, pedazos) private(i) \
    schedule(static, pedazos)
    for (i = 0; i < N; i++) {
        c[i] = a[i] + b[i];
    }

    // 4. Mostrar una muestra de los resultados
    std::cout << "Muestra de los primeros " << mostrar << " resultados:" << std::endl;
    std::cout << "Arreglo A: "; imprimeArreglo(a);
    std::cout << "Arreglo B: "; imprimeArreglo(b);
    std::cout << "Arreglo R: "; imprimeArreglo(c);

    return 0;
}

void imprimeArreglo(float* d) {
    for (int x = 0; x < mostrar; x++) {
        std::cout << d[x] << (x == mostrar - 1 ? "" : " | ");
    }
    std::cout << " [...]" << std::endl;
}