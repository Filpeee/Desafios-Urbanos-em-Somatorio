/**
 * @file graph.cpp
 * @brief Implementação dos métodos da classe Graph.
 */

#include "graph.hpp"
#include <queue>
#include <limits>
#include <iostream>

const long long INF = std::numeric_limits<long long>::max();

/**
 * @brief Construtor da classe Graph.
 * @param n Número de vértices (regiões) da cidade.
 */
Graph::Graph(int n) : num_vertices(n), adj_list(n + 1) {}

/**
 * @brief Adiciona uma rua (aresta bidirecional) ao grafo.
 */
void Graph::add_edge(int u, int v, int weight, int index) {
    adj_list[u].push_back({v, weight});
    adj_list[v].push_back({u, weight});
    streets.push_back({u, v, weight, index});
}

/**
 * @brief Algoritmo de Dijkstra para encontrar distâncias mínimas a partir de um vértice.
 * @param start_node Nó de origem.
 * @param forbidden_street_index Índice da rua proibida (opcional, usado em versões anteriores).
 * @return Vetor de distâncias mínimas.
 */
std::vector<long long> Graph::dijkstra(int start_node, int forbidden_street_index) {
    std::vector<long long> distances(num_vertices + 1, INF);

    using Node = std::pair<long long, int>;
    std::priority_queue<Node, std::vector<Node>, std::greater<Node>> pq;

    distances[start_node] = 0;
    pq.push({0, start_node});

    // Identifica a rua proibida (caso necessário)
    Street forbidden_street = {-1, -1, -1, -1};
    if (forbidden_street_index != -1) {
        for (const auto& street : streets) {
            if (street.original_index == forbidden_street_index) {
                forbidden_street = street;
                break;
            }
        }
    }

    while (!pq.empty()) {
        long long current_dist = pq.top().first;
        int u = pq.top().second;
        pq.pop();
        if (current_dist > distances[u]) continue;

        for (size_t i = 0; i < adj_list[u].size(); ++i) {
            int v = adj_list[u][i].first;
            int weight = adj_list[u][i].second;
            // Ignora a rua proibida (se houver)
            if (forbidden_street_index != -1 &&
                ((u == forbidden_street.u && v == forbidden_street.v) ||
                 (u == forbidden_street.v && v == forbidden_street.u))) {
                continue;
            }

            if (distances[u] != INF && distances[u] + weight < distances[v]) {
                distances[v] = distances[u] + weight;
                pq.push({distances[v], v});
            }
        }
    }

    return distances;
}

/**
 * @brief Ordena um vetor de inteiros usando Insertion Sort (para vetores pequenos).
 */
void Graph::insertion_sort(std::vector<int>& arr) {
    for (int i = 1; i < static_cast<int>(arr.size()); ++i) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

/**
 * @brief Busca em profundidade (DFS) usada para identificar pontes no subgrafo SCM.
 * @param u Vértice atual da busca.
 */
void Graph::find_bridges_dfs(int u) {
    disc[u] = low[u] = ++time_counter;

    for (size_t i = 0; i < spg_adj_list[u].size(); ++i) {
        int v = spg_adj_list[u][i].first;
        int street_index = spg_adj_list[u][i].second;
        if (v == parent[u]) continue; // Ignora a aresta de volta ao pai

        if (disc[v] != 0) {
            // Encontramos uma aresta de retorno (back edge)
            if (disc[v] < low[u]) low[u] = disc[v];
        } else {
            // Aresta de avanço (tree edge)
            parent[v] = u;
            find_bridges_dfs(v);

            // Atualiza low-link após retorno da recursão
            if (low[v] < low[u]) low[u] = low[v];

            // Condição de ponte: não há outro caminho que conecte v a ancestrais de u
            if (low[v] > disc[u]) {
                critical_streets_indices.push_back(street_index);
            }
        }
    }
}

/**
 * @brief Resolve as três partes do problema proposto.
 */
void Graph::solve() {
    // --- PARTE 1: Distância mínima entre 1 e N ---
    std::vector<long long> dist_from_1 = dijkstra(1);
    long long shortest_dist = dist_from_1[num_vertices];
    std::cout << "Parte 1: " << shortest_dist << std::endl;

    // --- PARTE 2: Ruas que pertencem a algum caminho mínimo ---
    std::vector<long long> dist_from_n = dijkstra(num_vertices);
    std::vector<int> part2_indices;

    for (const auto& street : streets) {
        if ((dist_from_1[street.u] != INF && dist_from_n[street.v] != INF &&
             dist_from_1[street.u] + street.weight + dist_from_n[street.v] == shortest_dist) ||
            (dist_from_1[street.v] != INF && dist_from_n[street.u] != INF &&
             dist_from_1[street.v] + street.weight + dist_from_n[street.u] == shortest_dist)) {
            part2_indices.push_back(street.original_index);
        }
    }

    std::cout << "Parte 2:";
    for (int index : part2_indices) std::cout << " " << index;
    std::cout << std::endl;

    // --- PARTE 3: Ruas críticas (pontes do subgrafo de caminhos mínimos) ---

    // 1. Inicializa estruturas auxiliares
    spg_adj_list.assign(num_vertices + 1, {});
    disc.assign(num_vertices + 1, 0);
    low.assign(num_vertices + 1, 0);
    parent.assign(num_vertices + 1, -1);
    critical_streets_indices.clear();
    time_counter = 0;

    // 2. Constrói o subgrafo de caminhos mínimos (SCM)
    for (int index : part2_indices) {
        const auto& street = streets[index - 1]; // índices 1-based
        spg_adj_list[street.u].push_back({street.v, street.original_index});
        spg_adj_list[street.v].push_back({street.u, street.original_index});
    }

    // 3. Executa DFS para identificar pontes
    for (int i = 1; i <= num_vertices; ++i) {
        if (disc[i] == 0) find_bridges_dfs(i);
    }

    // 4. Ordena e imprime os resultados
    insertion_sort(critical_streets_indices);
    std::cout << "Parte 3:";
    if (critical_streets_indices.empty())
        std::cout << " -1";
    else
        for (int index : critical_streets_indices) std::cout << " " << index;
    std::cout << std::endl;
}
