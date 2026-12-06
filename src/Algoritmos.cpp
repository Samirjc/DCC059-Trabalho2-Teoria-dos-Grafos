#include "Algoritmos.h"
#include <iostream>
#include <chrono>
#include <unordered_map>
#include <cmath>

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

Solucao Algoritmos::construirSolucaoRandomizada(const Grafo& grafo, double alfa, std::mt19937& gen) {
    Solucao solucao;
    const auto& todosNos = grafo.getNos();
    size_t totalVertices = todosNos.size();

    if (totalVertices == 0) {
        solucao.viavel = false;
        return solucao;
    }

    std::unordered_set<int> naArvore;

    // 1. Escolha randomizada da raiz inicial baseada no grau dos vértices
    struct Candidato {
        int id;
        int ganho;
    };

    std::vector<Candidato> candidatosRaiz;
    int maxGrau = -1;
    int minGrau = static_cast<int>(totalVertices) + 1;

    for (const auto& par : todosNos) {
        int grau = static_cast<int>(par.second->getArestas().size());
        candidatosRaiz.push_back({par.first, grau});
        if (grau > maxGrau) maxGrau = grau;
        if (grau < minGrau) minGrau = grau;
    }

    double limiteRaiz = maxGrau - alfa * (maxGrau - minGrau);
    std::vector<int> lrcRaiz;
    for (const auto& cand : candidatosRaiz) {
        if (cand.ganho >= limiteRaiz) {
            lrcRaiz.push_back(cand.id);
        }
    }

    std::uniform_int_distribution<size_t> distRaiz(0, lrcRaiz.size() - 1);
    int raizEscolhida = lrcRaiz[distRaiz(gen)];

    naArvore.insert(raizEscolhida);
    const No* noRaiz = grafo.getNo(raizEscolhida);

    if (noRaiz) {
        for (const Aresta& aresta : noRaiz->getArestas()) {
            int vizinhoId = aresta.getIdDestino();
            if (naArvore.find(vizinhoId) == naArvore.end()) {
                naArvore.insert(vizinhoId);
                solucao.arestas.push_back({raizEscolhida, vizinhoId});
            }
        }
    }

    // 2. Expansão iterativa usando Lista Restrita de Candidatos (LRC)
    while (naArvore.size() < totalVertices) {
        std::vector<Candidato> candidatos;
        int maxGanho = -1;
        int minGanho = static_cast<int>(totalVertices) + 1;

        for (int idNaArvore : naArvore) {
            const No* noAtual = grafo.getNo(idNaArvore);
            int ganho = contarNovosVizinhos(noAtual, naArvore);

            if (ganho > 0) {
                candidatos.push_back({idNaArvore, ganho});
                if (ganho > maxGanho) maxGanho = ganho;
                if (ganho < minGanho) minGanho = ganho;
            }
        }

        // Grafo desconexo (não há mais vizinhos alcançáveis)
        if (candidatos.empty()) {
            break;
        }

        // Monta a LRC com base no alfa
        double limite = maxGanho - alfa * (maxGanho - minGanho);
        std::vector<int> lrc;
        for (const auto& cand : candidatos) {
            if (cand.ganho >= limite) {
                lrc.push_back(cand.id);
            }
        }

        // Sorteia um candidato da LRC
        std::uniform_int_distribution<size_t> distCand(0, lrc.size() - 1);
        int idEscolhido = lrc[distCand(gen)];

        // Conecta todos os novos vizinhos do nó sorteado
        const No* noEscolhido = grafo.getNo(idEscolhido);
        for (const Aresta& aresta : noEscolhido->getArestas()) {
            int vizinhoId = aresta.getIdDestino();
            if (naArvore.find(vizinhoId) == naArvore.end()) {
                naArvore.insert(vizinhoId);
                solucao.arestas.push_back({idEscolhido, vizinhoId});
            }
        }
    }

    solucao.viavel = (naArvore.size() == totalVertices);
    identificarFolhas(grafo, solucao);
    return solucao;
}

Solucao Algoritmos::resolverRandomizado(const Grafo& grafo, double alfa, int iteracoes, unsigned int seed) {
    auto inicio = std::chrono::high_resolution_clock::now();

    std::mt19937 gen(seed); // Gerador Mersenne Twister inicializado com a semente
    Solucao melhorSolucao;
    melhorSolucao.algoritmo = "Guloso Randomizado (alfa=" + std::to_string(alfa) + ")";
    melhorSolucao.numFolhas = -1;
    melhorSolucao.viavel = false;

    for (int i = 0; i < iteracoes; ++i) {
        Solucao atual = construirSolucaoRandomizada(grafo, alfa, gen);

        // Guarda a melhor solução viável encontrada até agora
        if (atual.viavel && atual.numFolhas > melhorSolucao.numFolhas) {
            melhorSolucao = atual;
            melhorSolucao.algoritmo = "Guloso Randomizado (alfa=" + std::to_string(alfa) + ")";
        }
    }

    auto fim = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> duracao = fim - inicio;
    melhorSolucao.tempoExecucao = duracao.count();

    return melhorSolucao;
}

Solucao Algoritmos::resolverReativo(
    const Grafo& grafo,
    const std::vector<double>& alfas,
    int iteracoes,
    int blocoAtualizacao,
    unsigned int seed
) {
    auto inicio = std::chrono::high_resolution_clock::now();

    Solucao melhorSolucao;
    melhorSolucao.algoritmo = "Guloso Randomizado Reativo";
    melhorSolucao.numFolhas = -1;
    melhorSolucao.viavel = false;

    if (alfas.empty() || iteracoes <= 0) {
        return melhorSolucao;
    }

    std::mt19937 gen(seed);
    size_t m = alfas.size();

    // Vetores de controle estatístico para cada alfa
    std::vector<double> probabilidades(m, 1.0 / static_cast<double>(m));
    std::vector<double> somaQualidades(m, 0.0);
    std::vector<int> contagemUsos(m, 0);

    double melhorAlfaEscolhido = alfas[0];
    const double delta = 10.0; // Fator de acentuação padrão do GRASP Reativo

    for (int iter = 1; iter <= iteracoes; ++iter) {
        // 1. Sorteia um índice de alfa conforme as probabilidades atuais
        std::discrete_distribution<size_t> distAlfa(probabilidades.begin(), probabilidades.end());
        size_t idxAlfa = distAlfa(gen);
        double alfaAtual = alfas[idxAlfa];

        // 2. Constrói a solução usando o construtor randomizado já existente
        Solucao atual = construirSolucaoRandomizada(grafo, alfaAtual, gen);

        // 3. Registra o desempenho desse alfa (se a solução for viável)
        if (atual.viavel) {
            somaQualidades[idxAlfa] += static_cast<double>(atual.numFolhas);
            contagemUsos[idxAlfa]++;

            if (atual.numFolhas > melhorSolucao.numFolhas) {
                melhorSolucao = atual;
                melhorAlfaEscolhido = alfaAtual;
            }
        }

        // 4. A cada 'blocoAtualizacao' iterações, recalcula as probabilidades
        if (blocoAtualizacao > 0 && (iter % blocoAtualizacao == 0) && melhorSolucao.numFolhas > 0) {
            std::vector<double> q(m, 0.0);
            double somaQ = 0.0;

            for (size_t i = 0; i < m; ++i) {
                if (contagemUsos[i] > 0) {
                    double mediaAlfa = somaQualidades[i] / static_cast<double>(contagemUsos[i]);
                    // Razão (media / melhorGlobal) elevada a delta (maximização)
                    double razao = mediaAlfa / static_cast<double>(melhorSolucao.numFolhas);
                    q[i] = std::pow(razao, delta);
                } else {
                    // Garante chance mínima para alfas que ainda não foram testados no bloco
                    q[i] = std::pow(0.5, delta);
                }
                somaQ += q[i];
            }

            if (somaQ > 0.0) {
                for (size_t i = 0; i < m; ++i) {
                    probabilidades[i] = q[i] / somaQ;
                }
            }
        }
    }

    if (melhorSolucao.viavel) {
        melhorSolucao.algoritmo = "Guloso Randomizado Reativo (melhor alfa=" + std::to_string(melhorAlfaEscolhido) + ")";
    }

    auto fim = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> duracao = fim - inicio;
    melhorSolucao.tempoExecucao = duracao.count();

    return melhorSolucao;
}
