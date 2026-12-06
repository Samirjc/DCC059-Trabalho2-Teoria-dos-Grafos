#include "Grafos.h"
#include "Aresta.h"
#include "No.h"
#include <iostream>
#include <fstream> 
#include <queue>       // 🚀 OBRIGATÓRIO para a fila de prioridades
#include <climits>     // 🚀 OBRIGATÓRIO para o INT_MAX (simular infinito)
#include <algorithm>

Grafo::Grafo() {}

// Inserção na Tabela Hash
void Grafo::adicionarNo(int id, const std::string& nome) {
    // .count(id) retorna 1 se o ID já existir na tabela, ou 0 se estiver livre
    if (nos.count(id) > 0) {
        std::cout << "Erro: O ID " << id << " ja existe no grafo." << std::endl;
        return;
    }
    
    // Constrói o Nó com std::make_unique e o associa à chave 'id'
    nos[id] = std::make_unique<No>(id, nome);
}

// Deleção na Tabela Hash (O(1))
void Grafo::deletarNo(int id) {
    if (nos.count(id) == 0) {
        std::cout << "Erro: No com ID " << id << " nao existe." << std::endl;
        return;
    }

    // .erase(id) remove o nó da tabela e o unique_ptr limpa a memória RAM na hora!
    nos.erase(id); 
    
    std::cout << "No " << id << " deletado com sucesso!" << std::endl;
}

// Conexão Direta (Acesso O(1) sem laços for)
void Grafo::adicionarConexao(int idOrigem, int idDestino, int peso, bool ehDirecionada) {
    // Checa se ambos os nós existem na tabela hash antes de conectar
    if (nos.count(idOrigem) == 0 || nos.count(idDestino) == 0) {
        std::cout << "Erro: Origem ou Destino nao existem na tabela hash." << std::endl;
        return;
    }

    // .at(id) vai direto no endereço do nó sem fazer varredura linear
    nos.at(idOrigem)->adicionarAresta(idDestino, peso, ehDirecionada);

    // Se a aresta for de mão dupla, adiciona o caminho de volta
    if (!ehDirecionada) {
        nos.at(idDestino)->adicionarAresta(idOrigem, peso, ehDirecionada);
    }
}

// Impressão adaptada para Pares (Chave, Valor)
void Grafo::imprimirGrafo() const {
    std::cout << "\n=== ESTRUTURA DINAMICA DO GRAFO (HASH) ===" << std::endl;
    
    // Passamos por cada par da tabela hash
    for (const auto& par : nos) {
        const auto& noPtr = par.second; // par.second extrai o unique_ptr do Nó
        
        std::cout << "No " << noPtr->getId() << " [" << noPtr->getNome() << "]:" << std::endl;
        
        const auto& arestasDoNo = noPtr->getArestas();
        
        if (arestasDoNo.empty()) {
            std::cout << "  (Sem conexoes saindo deste no)" << std::endl;
        } else {
            for (const auto& aresta : arestasDoNo) {
                // Filtro de Segurança: se o nó de destino foi deletado, ignoramos a aresta órfã
                if (nos.count(aresta.getIdDestino()) == 0) {
                    continue; 
                }

                std::string nomeDest = nos.at(aresta.getIdDestino())->getNome();
                std::string seta = aresta.isDirecionada() ? " ──> " : " <──> ";
                
                std::cout << "  " << noPtr->getNome() << seta << nomeDest 
                          << " (Peso: " << aresta.getPeso() << ")" << std::endl;
            }
        }
        std::cout << "------------------------------------------" << std::endl;
    }
}

void Grafo::carregarDeArquivo(const std::string& nomeArquivo) {
    // 1. Abre o arquivo para leitura
    std::ifstream arquivo(nomeArquivo);

    // 2. Segurança: checa se o arquivo realmente existe e foi aberto
    if (!arquivo.is_open()) {
        std::cerr << "Erro: Nao foi possivel abrir o arquivo " << nomeArquivo << std::endl;
        return;
    }

    int totalVertices, totalArestas;
    // 3. Lê a primeira linha (número de vértices e arestas)
    arquivo >> totalVertices >> totalArestas;

    int origem, destino, peso, direcionadaInt;
    
    // 4. Lê o restante do arquivo linha por linha até o fim
    while (arquivo >> origem >> destino >> peso >> direcionadaInt) {
        // Converte o 0 ou 1 do arquivo para o tipo bool do C++
        bool ehDirecionada = (direcionadaInt == 1);

        // Se o nó de origem ainda não existe na tabela hash, cria ele automaticamente
        if (nos.count(origem) == 0) {
            adicionarNo(origem, "No_" + std::to_string(origem));
        }

        // Se o nó de destino ainda não existe na tabela hash, cria ele também
        if (nos.count(destino) == 0) {
            adicionarNo(destino, "No_" + std::to_string(destino));
        }

        // Conecta as duas cidades usando a lógica que já tínhamos pronto
        adicionarConexao(origem, destino, peso, ehDirecionada);
    }

    // 5. Fecha o arquivo de forma limpa
    arquivo.close();
    std::cout << "Grafo carregado com sucesso do arquivo " << nomeArquivo << "!" << std::endl;
}

void Grafo::buscarDijkstra(int idOrigem, int idDestino) {
    // 1. Segurança: checa se os nós existem na nossa tabela hash
    if (nos.count(idOrigem) == 0 || nos.count(idDestino) == 0) {
        std::cout << "Erro: Origem ou Destino nao existem no grafo." << std::endl;
        return;
    }

    // 2. Estruturas auxiliares do algoritmo mapeadas por ID
    std::unordered_map<int, int> distancias; // Guarda a menor distância até cada nó
    std::unordered_map<int, int> predecessores; // Guarda de qual nó nós viemos (para reconstruir o caminho)
    std::unordered_map<int, bool> visitados; // Guarda quem já foi processado de verdade

    // Inicializa todos os nós com distância "infinita" e não visitados
    for (const auto& par : nos) {
        int idNo = par.first;
        distancias[idNo] = INT_MAX;
        visitados[idNo] = false;
        predecessores[idNo] = -1; // -1 significa nenhum antecedente
    }

    // A distância da origem para ela mesma é zero
    distancias[idOrigem] = 0;

    // 3. Criando a Fila de Prioridades
    // Em C++, o par guardará: std::pair<distancia_acumulada, id_do_no>
    // Usamos 'std::greater' para fazer a fila priorizar o MENOR valor primeiro (Min-Heap)
    std::priority_queue<std::pair<int, int>, 
                        std::vector<std::pair<int, int>>, 
                        std::greater<std::pair<int, int>>> filaPrioridade;

    // Coloca o nó de origem na fila com distância 0
    filaPrioridade.push({0, idOrigem});

    // 4. O Laço Principal do Dijkstra
    while (!filaPrioridade.empty()) {
        // Extrai o nó com a menor distância atual
        int u = filaPrioridade.top().second;
        filaPrioridade.pop();

        // Se já visitamos esse nó com um caminho menor antes, ignora ele
        if (visitados[u]) continue;
        visitados[u] = true;

        // Se chegamos no destino, podemos parar a busca mais cedo!
        if (u == idDestino) break;

        // Vasculha todos os vizinhos do nó atual 'u' (O(K))
        for (const auto& aresta : nos.at(u)->getArestas()) {
            int v = aresta.getIdDestino();
            int pesoAresta = aresta.getPeso();

            // Filtro de segurança: se o vizinho foi deletado do grafo, ignora
            if (nos.count(v) == 0) continue;

            // Passo de Relaxamento: se passar por 'u' até 'v' for mais curto do que o que sabíamos antes...
            if (!visitados[v] && distancias[u] != INT_MAX && distancias[u] + pesoAresta < distancias[v]) {
                distancias[v] = distancias[u] + pesoAresta; // Atualiza com a nova menor distância
                predecessores[v] = u; // Salva o caminho
                filaPrioridade.push({distancias[v], v}); // Joga o vizinho atualizado na fila
            }
        }
    }

    // 5. Reconstrução e Impressão do resultado na tela
    if (distancias[idDestino] == INT_MAX) {
        std::cout << "Nao existe nenhum caminho ligando o No " << idOrigem << " ao No " << idDestino << std::endl;
        return;
    }

    std::cout << "\n=== ROTA MAIS CURTA ENCONTRADA (DIJKSTRA) ===" << std::endl;
    std::cout << "Distancia total acumulada: " << distancias[idDestino] << std::endl;

    // Reconstrói o caminho de trás para frente usando o mapa de predecessores
    std::vector<int> caminhoFinal;
    int atual = idDestino;
    while (atual != -1) {
        caminhoFinal.push_back(atual);
        atual = predecessores[atual];
    }
    // Inverte o vetor para mostrar na ordem correta (Origem -> Destino)
    std::reverse(caminhoFinal.begin(), caminhoFinal.end());

    // Imprime a rota de forma visual com os nomes dos nós
    std::cout << "Caminho: ";
    for (size_t i = 0; i < caminhoFinal.size(); i++) {
        int idNo = caminhoFinal[i];
        std::cout << nos.at(idNo)->getNome();
        if (i < caminhoFinal.size() - 1) std::cout << " ──> ";
    }
    std::cout << "\n============================================\n" << std::endl;
}