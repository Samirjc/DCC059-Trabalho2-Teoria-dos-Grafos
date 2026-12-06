#include <iostream>
#include "Grafos.h"
#include "Algoritmos.h"
#include "Verificador.h"

int main() {
    Grafo meuGrafo;
   
    // Carrega toda a estrutura dinamicamente a partir do arquivo txt
    meuGrafo.carregarDeArquivo("../instancias/Grafo.txt");

    std::vector<double> alfas = {0.05, 0.10, 0.15, 0.20, 0.30, 0.50};

    //Guloso
    Solucao s1 = Algoritmos::resolverGuloso(meuGrafo);
    //Randomizado
    Solucao s2 = Algoritmos::resolverRandomizado(meuGrafo, 0.20, 100, 42);
    //Reativo
    Solucao s3 = Algoritmos::resolverReativo(meuGrafo, alfas, 100, 20, 42); // 100 iterações, atualiza a cada 20

    Algoritmos::imprimirSolucao(s1);
    Algoritmos::imprimirSolucao(s2);
    Algoritmos::imprimirSolucao(s3);

    Verificador::verificarSolucao(meuGrafo, s3);

    return 0;
}