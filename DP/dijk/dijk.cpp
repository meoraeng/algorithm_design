#include <iostream>
#include <limits>
#include <queue>
#include <vector>

const int INF = std::numeric_limits<int>::max();
const int MAX_NODES = 100; // 최대 노드 수를 정의

int graph[MAX_NODES][MAX_NODES];
int dist[MAX_NODES];
bool visited[MAX_NODES];

void dijkstra(int n, int start) {
    std::fill(dist, dist + n, INF);
    std::fill(visited, visited + n, false);
    dist[start] = 0;

    using P = std::pair<int, int>; // first: distance, second: node
    std::priority_queue<P, std::vector<P>, std::greater<P>> pq;
    pq.push({0, start});

    while (!pq.empty()) {
        int u = pq.top().second;
        pq.pop();

        if (visited[u]) continue;
        visited[u] = true;

        for (int v = 0; v < n; ++v) {
            if (graph[u][v] != 0 && !visited[v]) {
                int weight = graph[u][v];
                if (dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                    pq.push({dist[v], v});
                }
            }
        }
    }
}

int main() {
    int n = 4; // 정점 수

    // 그래프 초기화 (모든 값을 0으로 초기화)
    std::fill(&graph[0][0], &graph[0][0] + sizeof(graph) / sizeof(int), 0);

    // 그래프를 인접 행렬로 표현
    graph[0][1] = 1;
    graph[0][2] = 4;
    graph[1][0] = 1;
    graph[1][2] = 2;
    graph[1][3] = 5;
    graph[2][0] = 4;
    graph[2][1] = 2;
    graph[2][3] = 1;
    graph[3][1] = 5;
    graph[3][2] = 1;

    int start = 0; // 시작 정점

    dijkstra(n, start);

    // 결과 출력
    for (int i = 0; i < n; ++i) {
        std::cout << "Distance from node " << start << " to node " << i << " is " << dist[i] << std::endl;
    }

    return 0;
}