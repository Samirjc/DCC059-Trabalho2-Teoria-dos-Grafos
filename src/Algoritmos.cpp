#include "Algoritmos.h"
#include <iostream>
#include <chrono>
#include <unordered_map>

// Conta quantos vizinhos de um nó ainda NÃO foram adicionados na árvore
int Algoritmos::contarNovosVizinhos(const No* no, const std::unordered_set<int>& naArvore) {
    if (!no) return 0;

    int novos = 0;
    for (const Aresta& aresta : no->getArestas()) {
        int vizinhoId = aresta.getIdDestino();
        // Se o vizinho ainda não está na árvore, ele se tornará uma nova folha
        if (naArvore.find(vizinhoId) == naArvore.end()) {
            novos++;
        }
    }
    return novos;
}

// Calcula o grau de cada vértice dentro da árvore gerada e identifica as folhas (grau == 1)
void Algoritmos::identificarFolhas(const Grafo& grafo, Solucao& solucao) {
    solucao.folhas.clear();
    solucao.numFolhas = 0;

    const auto& todosNos = grafo.getNos();
    if (todosNos.empty()) return;

    // Caso especial: grafo com apenas 1 vértice
    if (todosNos.size() == 1) {
        int unicoId = todosNos.begin()->first;
        solucao.folhas.push_back(unicoId);
        solucao.numFolhas = 1;
        return;
    }

    // Conta o grau de cada vértice considerando APENAS as arestas da árvore geradora
    std::unordered_map<int, int> grauNaArvore;
    for (const auto& par : todosNos) {
        grauNaArvore[par.first] = 0;
    }

    for (const auto& aresta : solucao.arestas) {
        grauNaArvore[aresta.first]++;
        grauNaArvore[aresta.second]++;
    }

    // Todo vértice com grau 1 na árvore é uma folha
    for (const auto& par : grauNaArvore) {
        if (par.second == 1) {
            solucao.folhas.push_back(par.first);
            solucao.numFolhas++;
        }
    }
}

Solucao Algoritmos::resolverGuloso(const Grafo& grafo) {
    auto inicio = std::chrono::high_resolution_clock::now();

    Solucao solucao;
    solucao.algoritmo = "Guloso";

    const auto& todosNos = grafo.getNos();
    size_t totalVertices = todosNos.size();

    if (totalVertices == 0) {
        solucao.viavel = false;
        return solucao;
    }

    std::unordered_set<int> naArvore;

    // 1. Escolha gulosa inicial: pega o vértice com maior grau no grafo original para ser a raiz
    int melhorRaiz = -1;
    int maiorGrau = -1;

    for (const auto& par : todosNos) {
        int idAtual = par.first;
        int grauAtual = static_cast<int>(par.second->getArestas().size());
        if (grauAtual > maiorGrau) {
            maiorGrau = grauAtual;
            melhorRaiz = idAtual;
        }
    }

    // Adiciona a raiz e expande todos os seus vizinhos iniciais (criando uma estrela)
    naArvore.insert(melhorRaiz);
    const No* noRaiz = grafo.getNo(melhorRaiz);

    if (noRaiz) {
        for (const Aresta& aresta : noRaiz->getArestas()) {
            int vizinhoId = aresta.getIdDestino();
            if (naArvore.find(vizinhoId) == naArvore.end()) {
                naArvore.insert(vizinhoId);
                solucao.arestas.push_back({melhorRaiz, vizinhoId});
            }
        }
    }

    // 2. Loop guloso: enquanto houver vértices fora da árvore, expande o nó da árvore que gera mais novas folhas
    while (naArvore.size() < totalVertices) {
        int melhorCandidato = -1;
        int maiorGanho = 0;

        for (int idNaArvore : naArvore) {
            const No* noAtual = grafo.getNo(idNaArvore);
            int ganho = contarNovosVizinhos(noAtual, naArvore);

            if (ganho > maiorGanho) {
                maiorGanho = ganho;
                melhorCandidato = idNaArvore;
            }
        }

        // Se nenhum nó da árvore tem vizinhos fora dela, o grafo é desconexo
        if (melhorCandidato == -1) {
            break;
        }

        // Conecta todos os vizinhos ainda não visitados do melhor candidato
        const No* noEscolhido = grafo.getNo(melhorCandidato);
        for (const Aresta& aresta : noEscolhido->getArestas()) {
            int vizinhoId = aresta.getIdDestino();
            if (naArvore.find(vizinhoId) == naArvore.end()) {
                naArvore.insert(vizinhoId);
                solucao.arestas.push_back({melhorCandidato, vizinhoId});
            }
        }
    }

    // 3. Valida se conectou todos os vértices (V - 1 arestas) e conta as folhas
    solucao.viavel = (naArvore.size() == totalVertices);
    identificarFolhas(grafo, solucao);

    auto fim = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> duracao = fim - inicio;
    solucao.tempoExecucao = duracao.count();

    return solucao;
}

void Algoritmos::imprimirSolucao(const Solucao& solucao) {
    std::cout << "========================================\n";
    std::cout << "Algoritmo: " << solucao.algoritmo << "\n";
    std::cout << "Status: " << (solucao.viavel ? "Viavel (Arvore Geradora Completa)" : "Inviavel (Grafo Desconexo)") << "\n";
    std::cout << "Numero de Folhas: " << solucao.numFolhas << "\n";
    std::cout << "Tempo de Execucao: " << solucao.tempoExecucao << " ms\n";

    std::cout << "Vertices Folha (" << solucao.folhas.size() << "): ";
    for (size_t i = 0; i < solucao.folhas.size(); ++i) {
        std::cout << solucao.folhas[i] << (i + 1 < solucao.folhas.size() ? ", " : "");
    }
    std::cout << "\n";

    std::cout << "Arestas da Arvore (" << solucao.arestas.size() << "): ";
    for (size_t i = 0; i < solucao.arestas.size(); ++i) {
        std::cout << "(" << solucao.arestas[i].first << ", " << solucao.arestas[i].second << ")"
                  << (i + 1 < solucao.arestas.size() ? ", " : "");
    }
    std::cout << "\n========================================\n";
}
