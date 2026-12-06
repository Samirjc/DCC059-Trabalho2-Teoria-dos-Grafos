#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <filesystem>
#include <iomanip>
#include <algorithm>
#include "Grafos.h"
#include "Algoritmos.h"
#include "Verificador.h"

namespace fs = std::filesystem;

// Função auxiliar para rodar a bateria completa de experimentos e gerar o CSV
void executarExperimentosCSV(const std::string& pastaInstancias, const std::string& caminhoCSV) {
    // Cria a pasta resultados/ caso ainda não exista
    fs::path pathCSV(caminhoCSV);
    if (pathCSV.has_parent_path()) {
        fs::create_directories(pathCSV.parent_path());
    }

    std::ofstream csv(caminhoCSV);
    if (!csv.is_open()) {
        std::cerr << "Erro ao criar arquivo CSV em: " << caminhoCSV << "\n";
        return;
    }

    // Cabeçalho do CSV alinhado com a Seção 6 do README
    csv << "instancia,algoritmo,parametro_alfa,execucoes,melhor_folhas,media_folhas,tempo_medio_ms,desvio_percentual,todas_validas\n";

    // Configurações padrão dos experimentos (10 sementes distintas)
    const std::vector<unsigned int> sementes = {10, 20, 30, 40, 50, 60, 70, 80, 90, 100};
    const std::vector<double> alfasRandomizado = {0.10, 0.20, 0.30, 0.50};
    const std::vector<double> alfasReativo = {0.05, 0.10, 0.15, 0.20, 0.30, 0.50};
    const int iteracoes = 100;
    const int blocoReativo = 20;

    // Lista e ordena todos os arquivos .txt da pasta de instâncias
    std::vector<fs::path> arquivosInstancias;
    if (fs::exists(pastaInstancias) && fs::is_directory(pastaInstancias)) {
        for (const auto& entry : fs::directory_iterator(pastaInstancias)) {
            if (entry.is_regular_file() && entry.path().extension() == ".txt") {
                arquivosInstancias.push_back(entry.path());
            }
        }
    }
    std::sort(arquivosInstancias.begin(), arquivosInstancias.end());

    if (arquivosInstancias.empty()) {
        std::cerr << "Nenhuma instancia .txt encontrada em: " << pastaInstancias << "\n";
        return;
    }

    std::cout << "Iniciando bateria de experimentos em " << arquivosInstancias.size() << " instancia(s)...\n";

    for (const auto& caminhoInst : arquivosInstancias) {
        std::string nomeInst = caminhoInst.filename().string();
        std::cout << "\n>>> Processando instancia: " << nomeInst << "\n";

        Grafo g;
        g.carregarDeArquivo(caminhoInst.string());

        struct LinhaResultado {
            std::string algoritmo;
            std::string paramAlfa;
            int execucoes;
            int melhorFolhas;
            double mediaFolhas;
            double tempoMedio;
            bool todasValidas;
        };

        std::vector<LinhaResultado> resultadosInstancia;
        int melhorGlobalInstancia = 0;

        // 1. Executa o Algoritmo Guloso (determinístico: 1 execução)
        Solucao solGuloso = Algoritmos::resolverGuloso(g);
        bool validoGuloso = Verificador::verificarSolucao(g, solGuloso, false);
        resultadosInstancia.push_back({
            "Guloso", "-", 1,
            solGuloso.numFolhas,
            static_cast<double>(solGuloso.numFolhas),
            solGuloso.tempoExecucao,
            validoGuloso
        });
        if (validoGuloso && solGuloso.numFolhas > melhorGlobalInstancia) {
            melhorGlobalInstancia = solGuloso.numFolhas;
        }

        // 2. Executa o Algoritmo Guloso Randomizado para cada valor de alfa (10 sementes)
        for (double alfa : alfasRandomizado) {
            int melhor = -1;
            double somaFolhas = 0.0;
            double somaTempo = 0.0;
            bool todasOk = true;

            for (unsigned int seed : sementes) {
                Solucao s = Algoritmos::resolverRandomizado(g, alfa, iteracoes, seed);
                bool ok = Verificador::verificarSolucao(g, s, false);
                if (!ok) todasOk = false;

                somaFolhas += s.numFolhas;
                somaTempo += s.tempoExecucao;
                if (s.numFolhas > melhor) melhor = s.numFolhas;
            }

            if (todasOk && melhor > melhorGlobalInstancia) {
                melhorGlobalInstancia = melhor;
            }

            std::ostringstream ossAlfa;
            ossAlfa << std::fixed << std::setprecision(2) << alfa;

            resultadosInstancia.push_back({
                "Randomizado",
                ossAlfa.str(),
                static_cast<int>(sementes.size()),
                melhor,
                somaFolhas / sementes.size(),
                somaTempo / sementes.size(),
                todasOk
            });
        }

        // 3. Executa o Algoritmo Guloso Randomizado Reativo (10 sementes)
        {
            int melhor = -1;
            double somaFolhas = 0.0;
            double somaTempo = 0.0;
            bool todasOk = true;

            for (unsigned int seed : sementes) {
                Solucao s = Algoritmos::resolverReativo(g, alfasReativo, iteracoes, blocoReativo, seed);
                bool ok = Verificador::verificarSolucao(g, s, false);
                if (!ok) todasOk = false;

                somaFolhas += s.numFolhas;
                somaTempo += s.tempoExecucao;
                if (s.numFolhas > melhor) melhor = s.numFolhas;
            }

            if (todasOk && melhor > melhorGlobalInstancia) {
                melhorGlobalInstancia = melhor;
            }

            resultadosInstancia.push_back({
                "Reativo",
                "adaptativo",
                static_cast<int>(sementes.size()),
                melhor,
                somaFolhas / sementes.size(),
                somaTempo / sementes.size(),
                todasOk
            });
        }

        // 4. Calcula o desvio percentual em relação à melhor solução da instância e grava no CSV
        csv << std::fixed << std::setprecision(4);
        for (const auto& res : resultadosInstancia) {
            double desvio = 0.0;
            if (melhorGlobalInstancia > 0) {
                desvio = ((static_cast<double>(melhorGlobalInstancia) - res.mediaFolhas) / melhorGlobalInstancia) * 100.0;
            }

            csv << nomeInst << ","
                << res.algoritmo << ","
                << res.paramAlfa << ","
                << res.execucoes << ","
                << res.melhorFolhas << ","
                << res.mediaFolhas << ","
                << res.tempoMedio << ","
                << desvio << ","
                << (res.todasValidas ? "SIM" : "NAO") << "\n";
        }
    }

    csv.close();
    std::cout << "\nExperimentos concluidos com sucesso! Resultados salvos em: " << caminhoCSV << "\n";
}

int main(int argc, char* argv[]) {
    // Modo 1: Experimento em lote gerando CSV
    // Uso: ./programa --experimento
    if (argc >= 2 && std::string(argv[1]) == "--experimento") {
        std::string pastaInst = (argc >= 3) ? argv[2] : "../instancias";
        std::string arquivoCSV = (argc >= 4) ? argv[3] : "../resultados/resultados.csv";
        executarExperimentosCSV(pastaInst, arquivoCSV);
        return 0;
    }

    // Modo 2: Execução individual via linha de comando (Seção 9 do README)
    // Uso: ./programa <arquivo_instancia> <guloso|randomizado|reativo> [alfa] [iteracoes] [bloco] [seed]
    if (argc >= 3) {
        std::string arquivoInst = argv[1];
        std::string modo = argv[2];

        Grafo g;
        g.carregarDeArquivo(arquivoInst);

        Solucao sol;
        if (modo == "guloso") {
            sol = Algoritmos::resolverGuloso(g);
        } else if (modo == "randomizado") {
            double alfa = (argc >= 4) ? std::stod(argv[3]) : 0.20;
            int iter = (argc >= 5) ? std::stoi(argv[4]) : 100;
            unsigned int seed = (argc >= 6) ? static_cast<unsigned int>(std::stoul(argv[5])) : 42;
            sol = Algoritmos::resolverRandomizado(g, alfa, iter, seed);
        } else if (modo == "reativo") {
            int iter = (argc >= 4) ? std::stoi(argv[3]) : 100;
            int bloco = (argc >= 5) ? std::stoi(argv[4]) : 20;
            unsigned int seed = (argc >= 6) ? static_cast<unsigned int>(std::stoul(argv[5])) : 42;
            std::vector<double> alfas = {0.05, 0.10, 0.15, 0.20, 0.30, 0.50};
            sol = Algoritmos::resolverReativo(g, alfas, iter, bloco, seed);
        } else {
            std::cerr << "Algoritmo invalido. Use: guloso, randomizado ou reativo.\n";
            return 1;
        }

        Algoritmos::imprimirSolucao(sol);
        Verificador::verificarSolucao(g, sol, true);
        return 0;
    }

    // Modo 3: Execução padrão sem argumentos (teste rápido)
    std::cout << "Uso por linha de comando:\n";
    std::cout << "  Bateria completa (CSV): ./programa --experimento\n";
    std::cout << "  Execucao individual:    ./programa ../instancias/V0030_d10.txt reativo 100 20 42\n\n";

    Grafo g;
    g.carregarDeArquivo("../instancias/V0030_d10.txt");

    Solucao s1 = Algoritmos::resolverGuloso(g);
    Algoritmos::imprimirSolucao(s1);
    Verificador::verificarSolucao(g, s1);

    return 0;
}
