#include "Aresta.h"

// O construtor implementado usando a lista de inicialização correta 🏎️
Aresta::Aresta(int destino, int pesoAresta, bool ehDirecionada) 
    : idDestino(destino), peso(pesoAresta), direcionada(ehDirecionada) {
    // Corpo vazio: tudo foi inicializado acima direto na memória
}

int Aresta::getIdDestino() const {
    return idDestino;
}

int Aresta::getPeso() const {
    return peso;
}

bool Aresta::isDirecionada() const {
    return direcionada;
}