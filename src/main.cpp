#include <iostream>
#include "Grafos.h"
#include "Algoritmos.h"

int main() {
    Grafo meuGrafo;
   
    // Carrega toda a estrutura dinamicamente a partir do arquivo txt
    meuGrafo.carregarDeArquivo("../instancias/Grafo.txt");

    // Guloso comum
     Solucao solGuloso = Algoritmos::resolverGuloso(meuGrafo);

     Algoritmos::imprimirSolucao(solGuloso);

     Solucao solRand = Algoritmos::resolverRandomizado(meuGrafo, 0.2, 50, 42); // alfa=0.2, 50 iterações, seed=42
     Algoritmos::imprimirSolucao(solRand);

    // Mostra o resultado na tela
    // meuGrafo.imprimirGrafo();
    return 0;
}