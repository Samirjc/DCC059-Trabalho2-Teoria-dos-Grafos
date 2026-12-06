#include <iostream>
#include "Grafos.h"

int main() {
    Grafo meuGrafo;

    // Carrega toda a estrutura dinamicamente a partir do arquivo txt
    meuGrafo.carregarDeArquivo("Grafo.txt");

    // Mostra o resultado na tela
    meuGrafo.imprimirGrafo();

    meuGrafo.buscarDijkstra(0, 8);
    return 0;
}