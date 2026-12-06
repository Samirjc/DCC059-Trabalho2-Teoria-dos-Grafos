#pragma once

#include <vector>
#include <unordered_set>
#include <utility>
#include <string>
#include "Grafos.h"

struct Solucao {
    std::string algoritmo;
    int numFolhas = 0;
    std::vector<std::pair<int, int>> arestas;
    std::vector<int> folhas;
    double tempoExecucao = 0.0;
    bool viavel = false;
};

class Algoritmos {
public:
    // Etapa 2 (Implementado agora)
    static Solucao resolverGuloso(const Grafo& grafo);

    // Impressão das soluções
    static void imprimirSolucao(const Solucao& solucao);

    // Próximas etapas (descomente quando for implementar)
    // static Solucao resolverRandomizado(const Grafo& grafo, double alfa, int iteracoes);
    // static Solucao resolverReativo(const Grafo& grafo, const std::vector<double>& alfas, int iteracoes, int blocoAtualizacao);

private:
    static int contarNovosVizinhos(const No* no, const std::unordered_set<int>& naArvore);
    static void identificarFolhas(const Grafo& grafo, Solucao& solucao);
};
