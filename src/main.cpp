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

    // Mostra o resultado na tela
    // meuGrafo.imprimirGrafo();
    return 0;
}