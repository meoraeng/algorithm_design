#include <iostream>
#include <vector>
#include <queue>
#include <ctime>
#include <cstdlib>
#include <climits>
#include <algorithm>
#include <cmath>
#include <random>

using namespace std;

const int INF = INT_MAX;  // 무한대를 의미하는 값
const int POPULATION_SIZE = 150;  // 인구 크기
const int GENERATIONS = 300;  // 세대 수
const double MUTATION_RATE = 0.05;  // 돌연변이 확률
const double CROSSOVER_RATE = 0.8;  // 교배 확률

struct Individual {
    vector<int> path;  // 경로를 저장하는 벡터
    int fitness;  // 경로의 총 비용
};

struct Node {
    int index;  // 노드의 인덱스
    int x;  // 노드의 x 좌표
    int y;  // 노드의 y 좌표
};

// 두 노드 간의 유클리드 거리를 계산하는 함수
double calculate_distance(const Node& a, const Node& b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

// 그래프를 초기화하는 함수
void initialize_graph(vector<vector<int>>& graph, const vector<Node>& node_data, int edges) {
    srand(time(0));
    int nodes = node_data.size();
    for (int i = 0; i < edges; ++i) {
        int u = rand() % nodes;
        int v = rand() % nodes;
        if (u != v) {  // 자기 자신으로 가는 간선은 제외
            int weight = static_cast<int>(calculate_distance(node_data[u], node_data[v]));
            graph[u][v] = weight;
            graph[v][u] = weight;  // 무방향 그래프
        }
    }
}

// 다익스트라 알고리즘으로 최단 경로를 찾는 함수
int dijkstra(int start_node, int goal_node, vector<vector<int>>& graph) {
    vector<int> distance(graph.size(), INF);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    pq.push({0, start_node});
    distance[start_node] = 0;

    while (!pq.empty()) {
        int dist = pq.top().first;
        int now = pq.top().second;
        pq.pop();

        if (distance[now] < dist) continue;

        for (int next = 0; next < graph[now].size(); ++next) {
            int cost = graph[now][next];
            if (cost != INF && distance[now] + cost < distance[next]) {
                distance[next] = distance[now] + cost;
                pq.push({distance[next], next});
            }
        }
    }
    return distance[goal_node];
}

// 휴리스틱 값을 생성하는 함수
void generate_heuristic(vector<int>& heuristic, const vector<Node>& node_data, int goal_node) {
    for (int i = 0; i < heuristic.size(); ++i) {
        heuristic[i] = static_cast<int>(calculate_distance(node_data[i], node_data[goal_node]));
    }
}

// A* 알고리즘으로 최단 경로를 찾는 함수
int astar(int start_node, int goal_node, vector<vector<int>>& graph, const vector<int>& heuristic) {
    vector<int> distance(graph.size(), INF);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    pq.push({0, start_node});
    distance[start_node] = 0;

    vector<bool> visited(graph.size(), false);

    while (!pq.empty()) {
        int current = pq.top().second;
        pq.pop();

        if (visited[current]) continue;
        visited[current] = true;

        if (current == goal_node) break;

        for (int next = 0; next < graph[current].size(); ++next) {
            int cost = graph[current][next];
            int new_cost = distance[current] + cost;
            if (cost != INF && new_cost < distance[next]) {
                distance[next] = new_cost;
                int priority = new_cost + heuristic[next];
                pq.push({priority, next});
            }
        }
    }
    return distance[goal_node];
}

// 무작위 경로를 생성하는 함수
vector<int> generate_random_path(int start_node, int goal_node, vector<vector<int>>& graph) {
    vector<int> path;
    path.push_back(start_node);
    int current_node = start_node;

    while (current_node != goal_node) {
        vector<int> neighbors;
        for (int next = 0; next < graph[current_node].size(); ++next) {
            if (graph[current_node][next] != INF) {
                neighbors.push_back(next);
            }
        }
        if (neighbors.empty()) break;
        int next_node = neighbors[rand() % neighbors.size()];
        path.push_back(next_node);
        current_node = next_node;
    }

    if (current_node != goal_node) path.clear();

    return path;
}

// 경로의 적응도를 계산하는 함수
int calculate_fitness(const vector<int>& path, const vector<vector<int>>& graph) {
    int total_cost = 0;
    for (size_t i = 0; i < path.size() - 1; ++i) {
        int u = path[i];
        int v = path[i + 1];
        if (graph[u][v] == INF) return INF;
        total_cost += graph[u][v];
    }
    return total_cost;
}

// 초기 개체군을 생성하는 함수
void initialize_population(vector<Individual>& population, int start_node, int goal_node, vector<vector<int>>& graph) {
    for (int i = 0; i < POPULATION_SIZE; ++i) {
        Individual ind;
        ind.path = generate_random_path(start_node, goal_node, graph);
        if (!ind.path.empty()) {
            ind.fitness = calculate_fitness(ind.path, graph);
        } else {
            ind.fitness = INF;
        }
        population.push_back(ind);
    }
}

// 개체군의 적응도를 평가하는 함수
void evaluate_population(vector<Individual>& population, const vector<vector<int>>& graph) {
    for (auto& ind : population) {
        if (ind.fitness == INF) {
            ind.fitness = calculate_fitness(ind.path, graph);
        }
    }
}

// 두 개체의 적응도를 비교하는 함수
bool compare_fitness(const Individual& a, const Individual& b) {
    return a.fitness < b.fitness;
}

// 토너먼트 선택 방식을 사용하여 부모 개체를 선택하는 함수
Individual tournament_selection(const vector<Individual>& population, const vector<double>& scaled_fitnesses) {
    int k = 3;
    vector<Individual> tournament;
    for (int i = 0; i < k; ++i) {
        int idx = rand() % POPULATION_SIZE;
        tournament.push_back(population[idx]);
    }
    return *min_element(tournament.begin(), tournament.end(), compare_fitness);
}

// 순서 교차를 사용하는 함수
pair<Individual, Individual> order_crossover(const Individual& parent1, const Individual& parent2) {
    int n = parent1.path.size();
    Individual child1, child2;
    child1.path.resize(n, -1);
    child2.path.resize(n, -1);

    int crossover_point1 = rand() % (n - 2) + 1;
    int crossover_point2 = rand() % (n - 2) + 1;

    if (crossover_point1 > crossover_point2) swap(crossover_point1, crossover_point2);

    for (int i = crossover_point1; i <= crossover_point2; ++i) {
        child1.path[i] = parent1.path[i];
        child2.path[i] = parent2.path[i];
    }

    auto fill_child = [&](Individual& child, const Individual& parent) {
        int current_pos = (crossover_point2 + 1) % n;
        for (int i = 0; i < n; ++i) {
            int parent_pos = (crossover_point2 + 1 + i) % n;
            int gene = parent.path[parent_pos];
            if (find(child.path.begin(), child.path.end(), gene) == child.path.end()) {
                child.path[current_pos] = gene;
                current_pos = (current_pos + 1) % n;
            }
        }
    };

    fill_child(child1, parent2);
    fill_child(child2, parent1);

    return {child1, child2};
}

// 돌연변이를 수행하는 함수
void mutate(Individual& ind, vector<vector<int>>& graph, int start_node, int goal_node) {
    int n = ind.path.size();
    int idx1 = rand() % (n - 2) + 1;
    int idx2 = rand() % (n - 2) + 1;
    swap(ind.path[idx1], ind.path[idx2]);
    if (ind.path[0] != start_node || ind.path[n - 1] != goal_node || calculate_fitness(ind.path, graph) == INF) {
        ind.path = generate_random_path(start_node, goal_node, graph);
        ind.fitness = calculate_fitness(ind.path, graph);
    }
}

// 적응도를 랭킹 방식으로 스케일링하는 함수
vector<double> rank_scaling(const vector<Individual>& population) {
    vector<double> scaled_fitnesses(population.size());
    vector<int> ranks(population.size());

    for (int i = 0; i < population.size(); ++i) {
        ranks[i] = i;
    }

    sort(ranks.begin(), ranks.end(), [&](int a, int b) {
        return population[a].fitness < population[b].fitness;
    });

    for (int i = 0; i < population.size(); ++i) {
        scaled_fitnesses[ranks[i]] = i + 1;
    }

    return scaled_fitnesses;
}

// 유전자 알고리즘을 수행하는 함수
void genetic_algorithm(int start_node, int goal_node, vector<vector<int>>& graph, vector<int>& best_path, int& best_cost) {
    vector<Individual> population;
    initialize_population(population, start_node, goal_node, graph);
    evaluate_population(population, graph);

    for (int generation = 0; generation < GENERATIONS; ++generation) {
        vector<Individual> new_population;

        vector<double> scaled_fitnesses = rank_scaling(population);

        while (new_population.size() < POPULATION_SIZE) {
            Individual parent1 = tournament_selection(population, scaled_fitnesses);
            Individual parent2 = tournament_selection(population, scaled_fitnesses);

            if ((double)rand() / RAND_MAX < CROSSOVER_RATE) {
                auto [child1, child2] = order_crossover(parent1, parent2);
                if ((double)rand() / RAND_MAX < MUTATION_RATE) mutate(child1, graph, start_node, goal_node);
                if ((double)rand() / RAND_MAX < MUTATION_RATE) mutate(child2, graph, start_node, goal_node);
                new_population.push_back(child1);
                new_population.push_back(child2);
            } else {
                new_population.push_back(parent1);
                new_population.push_back(parent2);
            }
        }

        population = new_population;
        evaluate_population(population, graph);

        sort(population.begin(), population.end(), compare_fitness);
        if (population[0].fitness < best_cost) {
            best_cost = population[0].fitness;
            best_path = population[0].path;
        }
    }
}

// 알고리즘 결과를 출력하는 함수
void print_result(const string& algorithm_name, double duration, int distance, int start_node, int end_node) {
    cout << algorithm_name << " 알고리즘의 최단경로 탐색 결과" << endl;
    if (distance == INF) {
        cout << end_node << "번 노드는 시작노드(" << start_node << ")에서 접근할 수 없습니다." << endl;
    } else {
        cout << "시작노드 " << start_node << "에서 " << end_node << "번 노드까지의 최단 거리 :  " << distance << endl;
    }
    cout << algorithm_name << " 측정 시간: " << duration << "초" << endl << endl;
}

// A* 알고리즘 결과를 출력하는 함수
void print_astar_result(double duration, int distance, int start_node, int end_node, int start_heuristic, int goal_heuristic) {
    cout << "A* 알고리즘의 최단경로 탐색 결과" << endl;
    if (distance == INF) {
        cout << end_node << "번 노드는 시작노드(" << start_node << ")에서 접근할 수 없습니다." << endl;
    } else {
        cout << "시작노드 " << start_node << "에서 " << end_node << "번 노드까지의 최단 거리 :  " << distance << endl;
    }
    cout << "시작노드의 휴리스틱 값: " << start_heuristic << endl;
    cout << "A* 측정 시간: " << duration << "초" << endl << endl;
}

// 유전자 알고리즘 결과를 출력하는 함수
void print_ga_result(double duration, const vector<int>& best_path, int best_cost, int start_node, int end_node) {
    cout << "유전자 알고리즘의 최단경로 탐색 결과" << endl;
    if (best_cost == INF) {
        cout << end_node << "번 노드는 시작노드(" << start_node << ")에서 접근할 수 없습니다." << endl;
    } else {
        cout << "시작노드 " << start_node << "에서 " << end_node << "번 노드까지의 최단 거리 :  " << best_cost << endl;
        cout << "경로: ";
        for (int node : best_path) {
            cout << node << " ";
        }
        cout << endl;
    }
    cout << "유전자 알고리즘 측정 시간: " << duration << "초" << endl << endl;
}

int main() {
    srand(time(0));  // 난수 초기화

    int nodes = 1019;  // 노드 수
    int edges = 2191;  // 간선 수
    int start_node = 17;  // 시작 노드
    int goal_node = 35;  // 목표 노드

    vector<Node> node_data(nodes);  // 노드 데이터를 저장할 벡터
    cout << "각 노드의 인덱스와 x, y 좌표를 입력하세요 (예: 0 1 2):" << endl;
    for (int i = 0; i < nodes; ++i) {
        cin >> node_data[i].index >> node_data[i].x >> node_data[i].y;
    }

    vector<vector<int>> graph(nodes, vector<int>(nodes, INF));  // 그래프 초기화

    initialize_graph(graph, node_data, edges);  // 그래프 초기화

    clock_t tm_on, tm_off;
    double duration;

    // 다익스트라 알고리즘 성능 측정 및 실행
    tm_on = clock();
    int dijkstra_distance = dijkstra(start_node, goal_node, graph);
    tm_off = clock();
    duration = (double)(tm_off - tm_on) / CLOCKS_PER_SEC;
    print_result("다익스트라", duration, dijkstra_distance, start_node, goal_node);

    // 휴리스틱 값 생성 (시간 측정 제외)
    vector<int> heuristic(nodes, 0);
    generate_heuristic(heuristic, node_data, goal_node);

    // A* 알고리즘 성능 측정 및 실행
    tm_on = clock();
    int a_star_distance = astar(start_node, goal_node, graph, heuristic);
    tm_off = clock();
    duration = (double)(tm_off - tm_on) / CLOCKS_PER_SEC;
    print_astar_result(duration, a_star_distance, start_node, goal_node, heuristic[start_node], heuristic[goal_node]);

    // 유전자 알고리즘 성능 측정 및 실행
    vector<int> best_path;
    int best_cost = INF;
    tm_on = clock();
    genetic_algorithm(start_node, goal_node, graph, best_path, best_cost);
    tm_off = clock();
    duration = (double)(tm_off - tm_on) / CLOCKS_PER_SEC;
    print_ga_result(duration, best_path, best_cost, start_node, goal_node);

    return 0;
}
