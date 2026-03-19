/**
 * @file main.cpp
 * @brief Ponto de entrada principal do programa.
 *
 */

#include <iostream>
#include "graph.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int num_regions, num_streets;
    std::cin >> num_regions >> num_streets;

    Graph city_graph(num_regions);
    for (int i = 0; i < num_streets; ++i) {
        int u, v, weight;
        std::cin >> u >> v >> weight;
        city_graph.add_edge(u, v, weight, i + 1); // Índice 1-based
    }

    city_graph.solve();
    return 0;
}