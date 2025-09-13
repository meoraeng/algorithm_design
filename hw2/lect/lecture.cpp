#include <iostream>
#include <vector>
#include <queue>
#include <ctime>
#include <cstdlib>
#include <climits>
#include <algorithm>
#include <random>

using namespace std;
// 정의되지 않은 노드간의 거리를 정의할 때 명시적으로 사용할 무한대값
const int INF = INT_MAX;
// 유전자 알고리즘에 사용할 파라미터값 (강의노트 추천 값 기준)
const int POPULATION_SIZE = 50;  // 인구 크기 (recommendation: 20-30, 50-100)
const int GENERATIONS = 500;      // 세대 수
const double MUTATION_RATE = 0.01; // 돌연변이 확률 (recommendation: 0.1%-1%)
const double CROSSOVER_RATE = 0.9; // 교배 확률(recommendation: 80%-95%)

// 유전자 알고리즘에서 사용되는 하나의 개체
struct Individual {
    vector<int> path; // 경로를 저장하는 벡터
    int fitness; // 해당 경로의 총 비용
};

// 그래프에 간선을 추가하는 함수(graph:인접리스트 형식으로 표현된 그래프, u v: 간선이 연결하는 두 정점의 번호, weight: 간선의 가중치)
void add_edge(vector<vector<pair<int, int>>>& graph, int u, int v, int weight) {
    graph[u].push_back({v, weight});
}
// 그래프를 초기화하고, 특정 간선들을 추가하는 함수 -> 이 함수를 통해 강노 64p의 그래프를 구현
void initialize_graph(vector<vector<pair<int, int>>>& graph) {
    add_edge(graph, 0, 1, 8); // 0에서 1,2,3으로 향하는 간선, 가중치는 8, 9, 10
    add_edge(graph, 0, 2, 9);
    add_edge(graph, 0, 3, 11);
    add_edge(graph, 1, 4, 10); // 1에서 4로 향하는 간선, 가중치는 10
    add_edge(graph, 2, 1, 6); // 2에서 1,3,4로 향하는 간선, 가중치는 6,3,1
    add_edge(graph, 2, 3, 3);
    add_edge(graph, 2, 4, 1);
    add_edge(graph, 3, 5, 8); // 3에서 5,6로 향하는 간선 가중치는 모두 8
    add_edge(graph, 3, 6, 8);
    add_edge(graph, 4, 7, 2); // 4에서 7로 향하는 간선 가중치는 2
    add_edge(graph, 5, 2, 12); // 5에서 2로 향하는 간선 가중치는 12
    add_edge(graph, 5, 7, 5); // 5에서 7로 향하는 간선 가중치는 5
    add_edge(graph, 6, 5, 7); // 6에서 5로 향하는 간선 가중치는 7
    add_edge(graph, 7, 6, 4); // 7에서 6으로 향하는 간선 가중치는 4
}

//다익스트라 알고리즘으로 구하는 최단경로 (우선순위 큐를 사용하여 가장 짧은 경로를 탐색)
void dijkstra(int start_node, vector<vector<pair<int, int>>>& graph, vector<int>& distance) {
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq; // 우선순위 큐 초기화
    pq.push({0, start_node}); // 시작 노드 초기화
    distance[start_node] = 0; // 시작 노드는 강노 예제 기준 0

    while (!pq.empty()) { // 큐가 빌 때까지 루프를 반복
        int dist = pq.top().first; // 큐에서 가장 짧은 거리를 가진 노드를 꺼내어 현재 거리 dist,와 현재 노드 now를 얻어냅니다.
        int now = pq.top().second;
        pq.pop();

        if (distance[now] < dist) continue; //현재 노드까지 거리가 이미 최단 거리로 기록된 거리보다 큰 경우 해당 노드를 무시하고 다음 노드를 처리

        for (auto &edge : graph[now]) { // 모든 인접노드를 검사
            int next = edge.first; // 다음 노드
            int cost = edge.second; // 간선의 가중치

            if (distance[now] != INF && distance[now] + cost < distance[next]) { // 각 인접노드에 대해 현재 노드를 거쳐 가는 경로가 더 짧으면
                distance[next] = distance[now] + cost; //인접노드의 최단 거리를 갱신하고
                pq.push({distance[next], next}); // 그 노드를 큐에 삽입
            }
        }
    }
}

// 주어진 휴리스틱 값이 없기 떄문에, 다익스트라 값을 기준으로 휴리스틱값 생성하여, A*에 사용할 휴리스틱을 초기화하는 함수
void generate_heuristic(vector<int>& heuristic, const vector<int>& dijk_distances) {
    for (int i = 0; i < heuristic.size(); ++i) {
        heuristic[i] = dijk_distances[i];
    }
}
// A*로 구하는 최단경로 (start&goal_node: 탐색을 시작할 시작 노드의 인덱스, &graph: 인접리스트 형식 그래프, distance: 각 노드까지의 최단거리를 저장한 벡터)
// heuristic: 각 노드의 휴리스틱 값을 저장하는 벡터
void astar(int start_node, int goal_node, vector<vector<pair<int, int>>>& graph, vector<int>& distance, const vector<int>& heuristic) {
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq; // pq를 최소힙으로 초기화
    pq.push({0, start_node}); // 시작 노드를 큐에 추가
    distance[start_node] = 0;// 초기 비용은 0

    vector<bool> visited(graph.size(), false); //방문 여부를 저장할 벡터 초기화

    while (!pq.empty()) { // pq가 빌때까지 반복
        int current = pq.top().second; // 우선순위가 가장 높은(현재) 노드를 선택하고
        pq.pop();

        if (visited[current]) continue; // 이미 방문한 노드면 처리를 생략
        visited[current] = true;

        if (current == goal_node) break; // 목표 노드에 도달한 경우 루프 종료

        for (auto &edge : graph[current]) { // 현재 노드의 모든 인접 노드를 검사
            int next = edge.first; // 인접 노드 및
            int cost = edge.second; // 간선의 가중치 추출

            int new_cost = distance[current] + cost; // 새로운 경로 비용 계산
            if (distance[current] != INF && new_cost < distance[next]) { // 새로운 경로가 더 짧은 경우 거리값 & 우선순위 큐 갱신
                distance[next] = new_cost;
                int priority = new_cost + heuristic[next];
                pq.push({priority, next});
            }
        }
    }
}

// 주어진 그래프에서 시작 노드에서 목표 노드까지의 무작위 경로를 생성(Random Selection)
// 초기 개체군을 다양하게 하기 위해 무작위 경로를 생성합니다. 
vector<int> generate_random_path(int start_node, int goal_node, vector<vector<pair<int, int>>>& graph) {
    vector<int> path; // 경로를 지정할 벡터 path 초기화
    path.push_back(start_node); // 시작 노드를 경로에 추가
    int current_node = start_node; // 현재 노드를 시작 노드로 설정

    while (current_node != goal_node) { // 현재 노드가 목표 노드가 아닌 동안 도는 루프문
        vector<int> neighbors; // 현재 노드의 이웃을 저장할 벡터 초기화
        for (const auto& edge : graph[current_node]) { // 현재 노드의 모든 이웃 노드를 neighbors에 추가
            neighbors.push_back(edge.first);
        }
        if (neighbors.empty()) break;  // 이웃 노드가 없으면(막다른 길) 루프를 종료
        int next_node = neighbors[rand() % neighbors.size()]; // 이웃 중 하나를 무작위로 선택하여 다음 노드로 설정
        path.push_back(next_node); // 선택된 노드를 경로에 추가
        current_node = next_node; // 현재 노드를 선택된 노드로 업데이트
    }

    if (current_node != goal_node) path.clear();  // 경로 유효성 검사, 만약 루프가 끝나고 현재 노드가 목표 노드가 아니면 경로를 비움

    return path; //생산된 경로 반환
}
// 개체(경로)의 적응도를 계산하는 함수 (적응도 scailing)
// 경로에 포함된 모든 간선의 가중치를 합산하여 총 비용을 계산, 적응도는 경로의 품질을 나타내며 적응도가 낮을 수록 품질이 낮다고 판단
int calculate_fitness(const vector<int>& path, const vector<vector<pair<int, int>>>& graph) {
    int total_cost = 0; // 경로의 총 비용을 저장할 변수를 초기화
    for (size_t i = 0; i < path.size() - 1; ++i) { //경로의 각 노드 u와 다음 노드 v를 순회
        int u = path[i];
        int v = path[i + 1];
        bool found = false; // 유효한 간선이 있는지 확인하는 데 사용되는 found변수 초기화
        for (const auto& edge : graph[u]) { //현재 노드의 모든 간선을 탐색
            if (edge.first == v) { // v로가는 간선이 있다면, 
                total_cost += edge.second; //그 간선의 가중치를 total_cost에 더합니다.
                found = true; // 유효 간선이 있으니 true로 바꾸고 반복을 종료
                break;
            }
        }
        if (!found) return INF; // 유효하지 않은 간선 처리, 만약 u->v로 가는 유효한 간선을 찾지 못한 경우 경로는 유효하지 않으니 무한대 처리
    }
    return total_cost;
}
// 유전자 알고리즘의 초기 개체군을 생성 (population 초기화), 각 경로의 적응도를 계산하여 저장
void initialize_population(vector<Individual>& population, int start_node, int goal_node, vector<vector<pair<int, int>>>& graph) {
    for (int i = 0; i < POPULATION_SIZE; ++i) { // 반복문을 통해 
        Individual ind; // 구조체로 정의해둔 개체군을 생성
        ind.path = generate_random_path(start_node, goal_node, graph); // 경로를 무작위로 생성하고
        // 경로의 유효성 검사 및 적응도를 계산
        if (!ind.path.empty()) {  // 경로가 유효한지(빈 경로가 아닌지) 검사
            ind.fitness = calculate_fitness(ind.path, graph); // 유효하면 calculate 함수 호출해서 경로 적응도 계산
        } else {
            ind.fitness = INF; // 유효하지 않은 경우 INF 설정
        }
        population.push_back(ind); // 초기화된 개체 ind를 개체군 population에 넣습니다
    }
}

// 초기화된 개체군에서 적응도가 무한대(INF)로 설정된 개체들의 적응도를 다시 계산하는 함수
void evaluate_population(vector<Individual>& population, const vector<vector<pair<int, int>>>& graph) {
    for (auto& ind : population) {
        if (ind.fitness == INF) { // inf인경우
            ind.fitness = calculate_fitness(ind.path, graph); //적응도를 다시 계산하여 유효한 값을 설정
        }
    }
}
// 두 개체의 적응도를 비교하여 선택(selection)에 사용
bool compare_fitness(const Individual& a, const Individual& b) {
    return a.fitness < b.fitness;
}
// 선택 기법으로 tournament selection를 하는 함수 <- 무작위 선택을 통해 다양한 개체가 선택될 수 있도록 하며, 우수한 개체(유전자)를 다음세대로 전달
// 토너먼트 방식으로 부모 개체를 선택(population:전체 개체군, scaled_fitnesss: 적응도 스케일링된 값)
Individual tournament_selection(const vector<Individual>& population, const vector<double>& scaled_fitnesses) {
    int k = 3; // 토너먼트 크기 설정
    vector<Individual> tournament;
    for (int i = 0; i < k; ++i) {
        int idx = rand() % POPULATION_SIZE; // 무작위 인덱스 생성
        tournament.push_back(population[idx]); // 무작위로 k개의 개체를 선택하여 토너먼트에 참가
    }
    return *min_element(tournament.begin(), tournament.end(), compare_fitness); // compare 함수로 토너먼트에서 적응도가 가장 낮은 개체를 반환
}

// 교배 기법으로 order crossover를 하는 함수 <- 두 부모의 크기가 달라도 적용 가능한 기법
// 두 부모 개체의 경로를 교차하여 두 자식 개체를 생성하는 교차 연산을 수행(부모의 순서를 유지하면서 채움 -> 다양성 확보, 유전 정보 보존, 경로 유지)
pair<Individual, Individual> order_crossover(const Individual& parent1, const Individual& parent2) {
    int n = parent1.path.size(); // n으로 부모 개체 경로를 저장
    Individual child1, child2; //자식 개체 둘 초기화
    child1.path.resize(n, -1); // 두 자식의 경로를 부모 개체의 크기만큼 초기화 하고 모든 값을 -1로 설정
    child2.path.resize(n, -1); 

    int crossover_point1 = rand() % (n - 2) + 1; // 두 교차 지점을 무작위로 설정합니다
    int crossover_point2 = rand() % (n - 2) + 1;

    if (crossover_point1 > crossover_point2) swap(crossover_point1, crossover_point2); // 교차 지점이 잘못 설정된 경우 두 지점을 서로 교환

    for (int i = crossover_point1; i <= crossover_point2; ++i) { // 교차 구간에 해당하는 부모의 유전자를 자식에게 복사
        child1.path[i] = parent1.path[i];
        child2.path[i] = parent2.path[i];
    }

    auto fill_child = [&](Individual& child, const Individual& parent) { // 자식 개체의 나머지 부분 채우는 함수
        int current_pos = (crossover_point2 + 1) % n; // 교차 구간 외의 나머지 부분은 
        for (int i = 0; i < n; ++i) { 
            int parent_pos = (crossover_point2 + 1 + i) % n; // 부모 개체의 유전자를 순서대로 채워넣기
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
// Swap 돌연변이 연산으로 경로의 일부를 무작위로 변경하여 탐색 공간을 넓히고 지역 최적해(local optimum)를 피하도록
void mutate(Individual& ind, vector<vector<pair<int, int>>>& graph, int start_node, int goal_node) {
    int n = ind.path.size(); // 경로 길이 저장
    int idx1 = rand() % (n - 2) + 1; // 무작위 인덱스 선택
    int idx2 = rand() % (n - 2) + 1;
    swap(ind.path[idx1], ind.path[idx2]); // 교환
    if (ind.path[0] != start_node || ind.path[n - 1] != goal_node || calculate_fitness(ind.path, graph) == INF) { // 경로 유효성 검사
        ind.path = generate_random_path(start_node, goal_node, graph); // + 재생성
        ind.fitness = calculate_fitness(ind.path, graph);
    }
}
// rank scailing으로 적응도를 scailing 하는 함수
// 개체들의 적응도를 순위로 변환하여, 개체 선택 과정에서 다양성을 증가, 특정 개체가 과도하게 선택되지 않도록
vector<double> rank_scaling(const vector<Individual>& population) {
    vector<double> scaled_fitnesses(population.size()); // 스케일링된 적응도 저장
    vector<int> ranks(population.size());  // 개체의 인덱스를 저장

    for (int i = 0; i < population.size(); ++i) {
        ranks[i] = i; // 인덱스 초기화
    }

    sort(ranks.begin(), ranks.end(), [&](int a, int b) { // // 적응도에 따른 정렬
        return population[a].fitness < population[b].fitness; 
    });

    for (int i = 0; i < population.size(); ++i) {
        scaled_fitnesses[ranks[i]] = i + 1; // 벡터의 각 인덱스에 순위를 저장 (1부터 시작)
    }

    return scaled_fitnesses;
}

// 유전자 알고리즘을 사용하여 최단 경로 문제 해결
void genetic_algorithm(int start_node, int goal_node, vector<vector<pair<int, int>>>& graph, vector<int>& best_path, int& best_cost) {
    // population 초기화 및 적응도 평가
    vector<Individual> population;
    initialize_population(population, start_node, goal_node, graph);
    evaluate_population(population, graph);

    // 세대수만큼 반복하여 개체군을 진화
    for (int generation = 0; generation < GENERATIONS; ++generation) {
        vector<Individual> new_population;

        vector<double> scaled_fitnesses = rank_scaling(population); // 적응도 스케일링 -> 다양성 유지

        while (new_population.size() < POPULATION_SIZE) { // new_population 벡터 초기화
            Individual parent1 = tournament_selection(population, scaled_fitnesses); // 토너먼트 선택으로 부모 1,2선택
            Individual parent2 = tournament_selection(population, scaled_fitnesses);

            if ((double)rand() / RAND_MAX < CROSSOVER_RATE) { 
                auto [child1, child2] = order_crossover(parent1, parent2); // 교차 비율에 따라 부묘 개체를 교차하여 자식 개체 생성
                if ((double)rand() / RAND_MAX < MUTATION_RATE) mutate(child1, graph, start_node, goal_node); // 돌연변이 확률에 따라 자식 개체를 돌연변이화
                if ((double)rand() / RAND_MAX < MUTATION_RATE) mutate(child2, graph, start_node, goal_node);
                new_population.push_back(child1); // 돌연변이가 적용된 자식 개체를 new_population에 추가
                new_population.push_back(child2);
            } else {
                new_population.push_back(parent1);
                new_population.push_back(parent2);
            }
        }
        // 개체군 업데이트 및 적응도 평가
        population = new_population;
        evaluate_population(population, graph);
        // 최적 경로 갱신
        sort(population.begin(), population.end(), compare_fitness); // population을 적응도 기준으로 정렬
        if (population[0].fitness < best_cost) {
            best_cost = population[0].fitness; // 현재 세대 최적 경로가 전체 최적 경로보다 좋으면, 경로와 비용 갱신
            best_path = population[0].path;
        }
    }
}

// 출력 형식에 맞춰서 알고리즘 수행 결과를 출력하는 함수들
// 다익스트라와 A*는 1:N으로 최단경로를 구한 값을 출력
void print_result(const string& algorithm_name, double duration, const vector<int>& distances, int start_node, int end_node) {
    cout << "12191735 김선우" << endl;
    cout << algorithm_name << " 알고리즘의 최단경로 탐색 결과" << endl;
    for (int i = 0; i < distances.size(); i++) {
        if (distances[i] == INF) {
            cout << i << "번 노드는 시작노드(" << start_node << ")에서 접근할 수 없습니다." << endl;
        } else {
            cout << "시작노드 " << start_node << "에서 " << i << "번 노드까지의 최단 거리 :  " << distances[i] << endl;
        }
    }
    cout << algorithm_name << " 측정 시간: " << duration << "초" << endl << endl;
}
// GA는 시작, 종료 노드에 대해 1:1로 수행하도록
void print_ga_result(double duration, const vector<int>& best_path, int best_cost, int start_node, int end_node) {
    cout << "12191735 김선우" << endl;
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
    srand(time(0)); // 난수 초기화
    int n = 8; // 정점의 개수
    vector<vector<pair<int, int>>> graph(n);

    // 그래프 초기화
    initialize_graph(graph);
    // 시작 정점은 0 목표 정점은 6으로 설정
    int start_node = 0;
    int end_node = 6; 

    // 다익스트라 알고리즘 성능 측정 및 실행
    vector<int> shortest_distances(n, INF);
    clock_t tm_on = clock();
    dijkstra(start_node, graph, shortest_distances);
    clock_t tm_off = clock();
    double dijkstra_result = (double)(tm_off - tm_on) / CLOCKS_PER_SEC;
    print_result("다익스트라", dijkstra_result, shortest_distances, start_node, end_node);

    // 휴리스틱 값 생성 (시간 측정 제외)
    vector<int> heuristic(n, 0); // 휴리스틱 배열 초기화
    generate_heuristic(heuristic, shortest_distances);

    // A* 알고리즘 성능 측정 및 실행
    vector<int> a_star_distances(n, INF);
    tm_on = clock();
    astar(start_node, end_node, graph, a_star_distances, heuristic);
    tm_off = clock();
    double a_star_result = (double)(tm_off - tm_on) / CLOCKS_PER_SEC;
    print_result("A*", a_star_result, a_star_distances, start_node, end_node);

    // 유전자 알고리즘 성능 측정 및 실행
    vector<int> best_path;
    int best_cost = INF;
    tm_on = clock();
    genetic_algorithm(start_node, end_node, graph, best_path, best_cost);
    tm_off = clock();
    double ga_result = (double)(tm_off - tm_on) / CLOCKS_PER_SEC;
    print_ga_result(ga_result, best_path, best_cost, start_node, end_node);

    return 0;
}