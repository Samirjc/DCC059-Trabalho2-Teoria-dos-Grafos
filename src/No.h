#pragma once
#include <vector>
#include <string>
#include "Aresta.h"

class No {
private:
    int id;
    std::string nome;
    std::vector<Aresta> arestas; // Guarda o vetor de arestas

public:
    // O construtor deve receber exatamente um int e uma const std::string&
    No(int idNo, const std::string& nomeNo);
    
    void adicionarAresta(int idDestino, int peso, bool ehDirecionada);
    int getId() const;
    std::string getNome() const;
    const std::vector<Aresta>& getArestas() const;
};