#include "Verificador.h"
#include <iostream>
#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <utility>

bool Verificador::verificarSolucao(const Grafo& grafo, const Solucao& solucao, bool exibirDetalhes) {
    const auto& todosNos = grafo.getNos();
    size_t totalVertices = todosNos.size();

    if (totalVertices == 0) {
        if (exibirDetalhes) std::cout << "[VERIFICADOR] Erro: Grafo vazio.\n";
        return false;
    }

    // 1. Verifica se a solução possui exatamente |V| - 1 arestas
    if (solucao.arestas.size() != totalVertices - 1) {
        if (exibirDetalhes) {
            std::cout << "[VERIFICADOR] Falha: Numero de arestas (" << solucao.arestas.size()
                      << ") diferente de |V|-1 (" << totalVertices - 1 << ").\n";
        }
        return false;
    }

    // Estruturas locais para montar a árvore isoladamente e auditar
    std::unordered_map<int, std::vector<int>> adjArvore;
    for (const auto& par : todosNos) {
        adjArvore[par.first] = {};
    }

    // 2 e 3. Verifica se todos os vértices e arestas pertencem ao grafo original (sem laços/duplicatas)
    for (const auto& arestaSol : solucao.arestas) {
        int u = arestaSol.first;
        int v = arestaSol.second;

        if (u == v) {
            if (exibirDetalhes) std::cout << "[VERIFICADOR] Falha: Laco detectado no vertice " << u << ".\n";
            return false;
        }

        const No* noU = grafo.getNo(u);
        const No* noV = grafo.getNo(v);
        if (!noU || !noV) {
            if (exibirDetalhes) std::cout << "[VERIFICADOR] Falha: Vertice inexistente na solucao (" << u << " ou " << v << ").\n";
            return false;
        }

        // Checa se a aresta (u, v) existe no grafo original
        bool arestaExiste = false;
        for (const Aresta& a : noU->getArestas()) {
            if (a.getIdDestino() == v) {
                arestaExiste = true;
                break;
            }
        }

        if (!arestaExiste) {
            if (exibirDetalhes) {
                std::cout << "[VERIFICADOR] Falha: Aresta (" << u << ", " << v << ") nao pertence ao grafo original.\n";
            }
            return false;
        }

        // Checa se a aresta já foi inserida na árvore (duplicata)
        for (int viz : adjArvore[u]) {
            if (viz == v) {
                if (exibirDetalhes) {
                    std::cout << "[VERIFICADOR] Falha: Aresta duplicada (" << u << ", " << v << ").\n";
                }
                return false;
            }
        }

        // Adiciona na lista de adjacência não-direcionada da árvore para checar conexidade e graus
        adjArvore[u].push_back(v);
        adjArvore[v].push_back(u);
    }

    // 4. Verifica conexidade via BFS (como ja temos |V|-1 arestas, conexo => sem ciclos)
    std::unordered_set<int> visitados;
    std::queue<int> fila;

    int verticeInicial = todosNos.begin()->first;
    visitados.insert(verticeInicial);
    fila.push(verticeInicial);

    while (!fila.empty()) {
        int atual = fila.front();
        fila.pop();

        for (int vizinho : adjArvore[atual]) {
            if (visitados.find(vizinho) == visitados.end()) {
                visitados.insert(vizinho);
                fila.push(vizinho);
            }
        }
    }

    if (visitados.size() != totalVertices) {
        if (exibirDetalhes) {
            std::cout << "[VERIFICADOR] Falha: A solucao nao e conexa (visitou "
                      << visitados.size() << " de " << totalVertices << " vertices).\n";
        }
        return false;
    }

    // 5. Recalcula o número real de folhas (grau == 1 na árvore)
    int folhasReais = 0;
    if (totalVertices == 1) {
        folhasReais = 1;
    } else {
        for (const auto& par : adjArvore) {
            if (par.second.size() == 1) {
                folhasReais++;
            }
        }
    }

    if (folhasReais != solucao.numFolhas) {
        if (exibirDetalhes) {
            std::cout << "[VERIFICADOR] Falha: Numero de folhas informado (" << solucao.numFolhas
                      << ") diverge da contagem real (" << folhasReais << ").\n";
        }
        return false;
    }

    if (exibirDetalhes) {
        std::cout << "[VERIFICADOR] OK! Solucao (" << solucao.algoritmo << ") 100% valida com "
                  << folhasReais << " folhas.\n";
    }

    return true;
}
