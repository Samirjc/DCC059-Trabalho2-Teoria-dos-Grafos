#pragma once
#include <unordered_map> // Necessário para a Tabela Hash
#include <memory>        // Necessário para std::unique_ptr
#include <string>
#include "No.h"          // O Grafo precisa conhecer a classe No completa

class Grafo {
private:
    // A chave (int) é o ID do nó. O valor é o ponteiro inteligente para o objeto No.
    std::unordered_map<int, std::unique_ptr<No>> nos;

public:
    // Construtor padrão
    Grafo();

    // Adiciona um nó associando-o diretamente à sua chave ID na tabela hash
    void adicionarNo(int id, const std::string& nome);

    // Remove um nó do sistema de forma limpa e instantânea (O(1))
    void deletarNo(int id);

    // Retorna o mapa de nós apenas para leitura
    const std::unordered_map<int, std::unique_ptr<No>>& getNos() const;

    // Retorna o ponteiro constante de um nó específico pelo ID (ou nullptr se não existir)
    const No* getNo(int id) const;

    // Conecta dois nós direto pelo ID (suporta pesos e direcionamento)
    void adicionarConexao(int idOrigem, int idDestino, int peso, bool ehDirecionada);

    // Imprime a estrutura varrendo as chaves da tabela hash
    void imprimirGrafo() const;

    void carregarDeArquivo(const std::string& nomeArquivo);

    void buscarDijkstra(int idOrigem, int idDestino);
};