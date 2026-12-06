#pragma once

#include "Grafos.h"
#include "Algoritmos.h"

class Verificador {
public:
    // Retorna true se a solução atender a todos os 5 critérios de validade
    // Se 'exibirDetalhes' for true, imprime o relatório de auditoria no terminal
    static bool verificarSolucao(const Grafo& grafo, const Solucao& solucao, bool exibirDetalhes = true);
};
