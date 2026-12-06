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
//retorna todos os nós 
const std::unordered_map<int, std::unique_ptr<No>>& Grafo::getNos() const {
    return nos;
}

// Pega o nó pelo ID
const No* Grafo::getNo(int id) const {
    auto it = nos.find(id);
    if (it != nos.end()) {
        return it->second.get(); // .get() extrai o ponteiro bruto de dentro do unique_ptr
    }
    return nullptr;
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
