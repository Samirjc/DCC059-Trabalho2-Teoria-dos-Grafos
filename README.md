# DCC059-Trabalho2-Teoria-dos-Grafos

## Tema A: Árvore Geradora com Máximo de Folhas

**Disciplina:** DCC059 – Teoria dos Grafos  
**Instituição:** Universidade Federal de Juiz de Fora (UFJF)  
**Linguagem de programação:** C++

---

## 1. Descrição do Problema

O problema da **Árvore Geradora com Máximo de Folhas** (*Maximum Leaf Spanning Tree*) consiste em encontrar, dado um grafo conexo e não direcionado \(G=(V,E)\), uma árvore geradora \(T\) que maximize a quantidade de folhas.

Uma folha é definida como um vértice cujo grau na árvore geradora é igual a 1.

O objetivo é maximizar a quantidade de vértices com grau 1 na árvore geradora.

Formalmente:

\[
\max \left| \{v \in V : grau_T(v)=1\} \right|
\]

Uma árvore geradora deve atender às seguintes condições:

- Conter todos os vértices do grafo original.
- Utilizar somente arestas pertencentes ao grafo original.
- Ser conexa e não possuir ciclos.
- Possuir exatamente \(|V|-1\) arestas.

## 2. Aplicação Prática

Uma aplicação desse problema está presente em redes de sensores, especialmente em sistemas de monitoramento ambiental e detecção de incêndios florestais.

Nesse cenário, os vértices representam sensores e as arestas representam possíveis conexões entre eles. Os vértices internos da árvore formam a estrutura principal de comunicação da rede, enquanto os vértices folha representam sensores conectados à estrutura por uma única ligação.

A busca por uma árvore geradora com o maior número de folhas permite estudar diferentes configurações para a organização dessas redes.

## 3. Objetivos do Projeto

O projeto tem como objetivo desenvolver e analisar algoritmos heurísticos para encontrar boas soluções para o problema da Árvore Geradora com Máximo de Folhas.

Entre os objetivos específicos estão:

- Implementar diferentes estratégias heurísticas para o problema.
- Comparar a qualidade das soluções encontradas.
- Avaliar o desempenho computacional dos algoritmos.
- Verificar a validade das árvores geradoras produzidas.
- Analisar o comportamento dos algoritmos considerando diferentes instâncias e parâmetros.

## 4. Algoritmos Propostos

O projeto contempla três abordagens:

### 4.1. Algoritmo Guloso

Constrói uma solução de forma incremental, utilizando critérios de escolha local para buscar uma árvore geradora com o maior número possível de folhas.

### 4.2. Algoritmo Guloso Randomizado

Introduz aleatoriedade no processo de construção da solução, permitindo diferentes escolhas durante as execuções e ampliando a exploração de alternativas.

O algoritmo utilizará o parâmetro \(\alpha\) (alfa) para controlar o nível de aleatoriedade.

### 4.3. Algoritmo Guloso Randomizado Reativo

Adapta os valores de \(\alpha\) durante a execução, utilizando os resultados obtidos em iterações anteriores para orientar a escolha dos parâmetros nas próximas etapas.

## 5. Verificação das Soluções

Será desenvolvido um mecanismo independente de verificação, responsável por avaliar a validade das árvores geradoras produzidas pelos algoritmos.

O verificador deverá confirmar se:

- Todos os vértices do grafo original estão presentes na solução.
- Todas as arestas utilizadas pertencem ao grafo original.
- A solução possui exatamente \(|V|-1\) arestas.
- A solução é conexa e não possui ciclos.
- O valor da função objetivo corresponde à quantidade real de folhas da árvore.

A verificação independente permitirá garantir que somente soluções válidas sejam consideradas nos experimentos e nas análises dos resultados.

## 6. Experimentos e Análise dos Resultados

Os algoritmos serão avaliados utilizando diferentes instâncias de grafos e valores do parâmetro \(\alpha\).

Os experimentos considerarão:

- Diferentes valores do parâmetro \(\alpha\).
- Dez execuções de cada algoritmo por instância e por configuração de parâmetro, conforme os requisitos do trabalho.
- Diferentes sementes aleatórias para as execuções.
- Melhor solução encontrada.
- Média dos melhores valores obtidos nas execuções.
- Tempo médio de processamento.
- Desvio percentual em relação à melhor solução conhecida.

Também será analisada a influência dos parâmetros utilizados em cada algoritmo.

Os resultados serão armazenados em arquivos CSV para facilitar a organização, comparação e análise dos experimentos.

## 7. Tecnologias Utilizadas

- **Linguagem:** C++.
- **Controle de versão:** Git.
- **Repositório:** GitHub.
- **Organização dos resultados:** arquivos CSV.
- **Documentação:** Markdown e LaTeX.

## 8. Estrutura do Projeto

A estrutura inicial proposta para o projeto é:

```text
trabalho2-grafos/
│
├── README.md
├── src/
│   ├── main.cpp
│   ├── Grafo.cpp
│   ├── Grafo.h
│   ├── No.cpp
│   ├── No.h
│   ├── Aresta.cpp
│   ├── Aresta.h
│   ├── Algoritmo.cpp
│   ├── Algoritmo.h
│   ├── Guloso.cpp
│   ├── Randomizado.cpp
│   ├── Reativo.cpp
│   ├── Verificador.cpp
│   └── Verificador.h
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
```

**Observação:** a estrutura apresentada é uma proposta inicial e poderá ser modificada durante o desenvolvimento do projeto.

## 9. Execução do Programa

As instruções de compilação e execução serão adicionadas após a implementação dos algoritmos.

O programa deverá permitir a execução das diferentes abordagens por linha de comando, com a possibilidade de informar seus respectivos parâmetros, como o valor de \(\alpha\), a quantidade de iterações e o tamanho dos blocos, quando aplicável.

