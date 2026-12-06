#pragma once

#include <vector>
#include <unordered_set>
#include <utility>
#include <string>
#include <random>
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
    // Etapa 2 (Guloso)
    static Solucao resolverGuloso(const Grafo& grafo);

    // Etapa 3 (Randomizado)
    static Solucao resolverRandomizado(const Grafo& grafo, double alfa, int iteracoes, unsigned int seed = 42);

    // Impressão das soluções
    static void imprimirSolucao(const Solucao& solucao);

    // Próximas etapas (descomente quando for implementar)
    // static Solucao resolverRandomizado(const Grafo& grafo, double alfa, int iteracoes);
    // static Solucao resolverReativo(const Grafo& grafo, const std::vector<double>& alfas, int iteracoes, int blocoAtualizacao);

private:
    static int contarNovosVizinhos(const No* no, const std::unordered_set<int>& naArvore);
    static void identificarFolhas(const Grafo& grafo, Solucao& solucao);

    // Construtor de uma única iteração randomizada (será usado pelo Randomizado e pelo Reativo)
    static Solucao construirSolucaoRandomizada(const Grafo& grafo, double alfa, std::mt19937& gen);
};
