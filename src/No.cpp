#include "Aresta.h"
#include "No.h"
#include <iostream>

// Garanta que a ordem dos tipos está idêntica ao .h (int, const std::string&)
// E que a lista de inicialização segue a ordem correta das variáveis privadas:
No::No(int idNo, const std::string& nomeNo) : id(idNo), nome(nomeNo) {
    // Corpo vazio e SEM ponto e vírgula no fechamento das chaves
}

void No::adicionarAresta(int idDestino, int peso, bool ehDirecionada) {
    // Passa os 3 parâmetros corretos para o construtor da Aresta
    arestas.emplace_back(idDestino, peso, ehDirecionada); 
}

int No::getId() const {
    return id;
}

std::string No::getNome() const {
    return nome;
}

const std::vector<Aresta>& No::getArestas() const {
    return arestas;
}