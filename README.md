# DCC059-Trabalho2-Teoria-dos-Grafos

Trabalho 2 – Árvore Geradora com Máximo de Folhas
Disciplina: DCC059 – Teoria dos Gráficos
Instituição: Universidade Federal de Juiz de Fora (UFJF)
Linguagem de programação: C++

1. Descrição do Problema
O problema da Árvore Geradora com Máximo de Folhas consiste em encontrar, dado um gráfico conectado e não ponderado (G = (V,E)), uma árvore geradora (T) que contém o maior número possível de folhas.

Uma folha é definida como um vértice cujo grau na árvore geradora é igual a 1.

O objetivo é maximizar a quantidade de vértices com grau 1 na árvore geradora:

[ máx |{ v ∈ V : grauT(v) = 1 }|. ]

Uma árvore geradora deve conectar todos os vértices do grafo original, sem formar ciclos e utilizando apenas arestas pertencentes ao grafo.

2. Aplicação Prática
Uma aplicação desse problema está presente em redes de sensores, especialmente em sistemas de monitoramento e detecção de incêndios florestais.

Nesse cenário, os vértices internos da árvore formam a estrutura principal de comunicação da rede, enquanto os vértices folha representam sensores conectados à estrutura por uma única ligação.

A busca por uma árvore geradora com o maior número de folhas permite estudar diferentes configurações para a organização dessas redes.

3. Objetivo do Projeto
Desenvolver, em C++, algoritmos heurísticos para encontrar boas soluções para o problema da Árvore Geradora com Máximo de Folhas.

O projeto contempla a implementação e comparação de diferentes estratégias, considerando a qualidade das soluções encontradas e o tempo de processamento.

4. Algoritmos
O projeto deverá contemplar três abordagens:

Algoritmo Guloso: construiu uma solução por meio de escolhas locais, seguindo uma estratégia de seleção de vértices e arestas.
Algoritmo Guloso Randomizado: utiliza escolhas selecionadas controladas pelo parâmetro α para gerar diferentes soluções.
Algoritmo Guloso Randomizado Reativo: adapta as probabilidades associadas aos valores de α durante a execução, buscando melhorar a qualidade das soluções.
5. Verificação das Soluções
Será desenvolvido um selecionado independente de algoritmos construtivos, responsável por avaliar a validade das árvores geradoras produzidas.

O selecionado deverá verificar:

Se todos os vértices do grafo estão conectados;
Se todas as arestas utilizadas pertencem ao grafo original;
Se a solução possui exatamente (|V|-1) arestas;
Se a solução não contém ciclos;
Se o valor da função objetivo corresponder à quantidade real de folhas da árvore.
6. Experimentos e Análise dos Resultados
Os algoritmos serão avaliados utilizando diferentes instâncias do problema e valores do parâmetro α.

Os experimentos devem ser considerados:

Melhor solução encontrada;
Média das soluções encontradas;
Tempo médio de execução;
Desvio percentual em relação à melhor solução conhecida;
Influência dos parâmetros utilizados em cada algoritmo.
Os resultados serão armazenados em arquivos CSV para facilitar a organização, comparação e análise dos experimentos.

7. Tecnologias Utilizadas
Linguagem: C++;
título de versão: Git;
Repositório: GitHub;
Organização dos resultados: arquivos CSV;
Documentação: Markdown e LaTeX.

8. Estrutura Prévia do Projeto
trabalho2-grafos/
│
├── README.md
├── src/
│   ├── main.cpp
│   ├── Grafo.cpp
│   ├── Grafo.h
│   ├── Guloso.cpp
│   ├── Randomizado.cpp
│   ├── Reativo.cpp
│   └── Verificador.cpp
│
├── instancias/
│   └── arquivos de entrada
│
├── resultados/
│   └── resultados.csv
│
├── relatorio/
│   └── relatorio.tex
│
└── .gitignore
Observação: a estrutura apresentada é uma proposta inicial e poderá ser modificada durante o desenvolvimento.

10. Execução do Programa
As instruções de construção e execução serão adicionadas após a implementação dos algoritmos.

O programa deverá permitir a execução de diferentes algoritmos por linha de comando, com suas respectivas partes e possibilidade de informar uma parcela de randomização.

10. Considerações Finais
O projeto busca aplicar os conceitos de Teoria dos Grafos e Otimização Combinatória por meio do desenvolvimento de heurísticas para o problema da Árvore Geradora com Máximo de Folhas.

Além da implementação, serão realizadas verificações, experimentos e análises comparativas para avaliar o comportamento e a qualidade das soluções produzidas pelos algoritmos.
