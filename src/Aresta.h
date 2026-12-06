#pragma once

class Aresta {
private:
    int idDestino;    // ID do nó para onde o caminho vai
    int peso;         // Peso/custo da conexão
    bool direcionada; // true se for mão única, false se for mão dupla

public:
    // O construtor deve receber exatamente estes 3 parâmetros
    Aresta(int destino, int pesoAresta, bool ehDirecionada);

    // Métodos Getters constantes para leitura segura
    int getIdDestino() const;
    int getPeso() const;
    bool isDirecionada() const;
};