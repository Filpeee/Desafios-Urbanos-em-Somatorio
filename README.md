# Desafios Urbanos em Somatório

## Sobre o Projeto
Este projeto analisa a infraestrutura de transporte de uma cidade fictícia (Somatório) para identificar locais para a construção de novas áreas verdes, garantindo que a remoção de ruas não prejudique rotas essenciais. A cidade foi modelada como um grafo ponderado não-direcionado com $N$ regiões e $M$ ruas.

## Algoritmos e Estruturas de Dados
O problema foi dividido em três etapas computacionais:
* **Caminho Mínimo:** Cálculo da menor distância entre a praça central e o parque utilizando o Algoritmo de Dijkstra.
* **Mapeamento de Rotas:** Identificação de todas as ruas que fazem parte de pelo menos um caminho mínimo, aplicando Dijkstra a partir da origem e do destino.
* **Ruas Críticas (Pontes):** Identificação de ruas cuja remoção aumentaria o custo do trajeto. Foi implementado um algoritmo baseado em Busca em Profundidade (DFS), similar ao de Tarjan, para encontrar pontes no Subgrafo de Caminhos Mínimos.

## Complexidade
* **Tempo:** $O(M\cdot log~N)$.
* **Memória:** $O(N+M)$ utilizando listas de adjacência.
