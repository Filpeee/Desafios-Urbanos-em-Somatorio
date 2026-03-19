/**
 * @file graph.hpp
 * @brief Declaração da classe Graph e da estrutura Street para representar a cidade e suas ruas.
 */

#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <vector>
#include <utility>

/**
 * @struct Street
 * @brief Representa uma rua (aresta) no grafo da cidade.
 */
struct Street {
    int u;              ///< Extremidade 1 da rua
    int v;              ///< Extremidade 2 da rua
    int weight;         ///< Distância (peso) da rua
    int original_index; ///< Índice original da rua (1-based)
};

/**
 * @class Graph
 * @brief Modela o mapa da cidade como um grafo ponderado e não-direcionado.
 */
class Graph {
private:
    // --- Estrutura principal do grafo ---
    int num_vertices; 
    std::vector<std::vector<std::pair<int, int>>> adj_list; ///< Lista de adjacência: {vizinho, peso}
    std::vector<Street> streets; ///< Vetor com todas as ruas (arestas)

    // --- Funções auxiliares ---
    void insertion_sort(std::vector<int>& arr);

    // --- Estruturas adicionais para a Parte 3 (detecção de pontes) ---
    std::vector<std::vector<std::pair<int, int>>> spg_adj_list; ///< Subgrafo de Caminhos Mínimos (SCM)
    std::vector<int> disc, low, parent; ///< Vetores usados na DFS para detectar pontes
    int time_counter = 0; ///< Contador global de tempo da DFS
    std::vector<int> critical_streets_indices; ///< Armazena os índices das ruas críticas

    void find_bridges_dfs(int u); ///< DFS recursiva para detectar pontes no SCM
    
public:
    Graph(int n);
    void add_edge(int u, int v, int weight, int index);
    std::vector<long long> dijkstra(int start_node, int forbidden_street_index = -1);
    void solve();
};

#endif // GRAPH_HPP