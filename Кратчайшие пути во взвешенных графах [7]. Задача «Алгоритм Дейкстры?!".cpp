#include <bits/stdc++.h>
using namespace std;

const long long INF = 1e18;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    // Список смежности: для каждой вершины храним пары {сосед, вес}
    vector<vector<pair<int, long long>>> graph(n + 1);

    // Чтение ребер
    for (int i = 0; i < m; i++) {
        int u, v;
        long long w;
        cin >> u >> v >> w;
        graph[u].push_back({v, w});  // Ориентированное ребро u -> v
    }

    // dist[i] - кратчайшее расстояние от вершины 1 до i
    vector<long long> dist(n + 1, INF);

    // parent[i] - предыдущая вершина на кратчайшем пути к i
    vector<int> parent(n + 1, -1);

    // Приоритетная очередь {расстояние, вершина}, min-heap
    priority_queue<pair<long long, int>,
                   vector<pair<long long, int>>,
                   greater<pair<long long, int>>> pq;

    // Начинаем с вершины 1
    dist[1] = 0;
    pq.push({0, 1});

    // Алгоритм Дейкстры
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        // Если расстояние устарело, пропускаем
        if (d != dist[u]) continue;

        // Если дошли до вершины n, можно остановиться (оптимизация)
        if (u == n) break;

        // Обходим все ребра из вершины u
        for (auto [v, w] : graph[u]) {
            // Если нашли более короткий путь к v
            if (dist[v] > dist[u] + w) {
                dist[v] = dist[u] + w;
                parent[v] = u;  // Запоминаем предыдущую вершину
                pq.push({dist[v], v});
            }
        }
    }

    // Если путь до вершины n не найден
    if (dist[n] == INF) {
        cout << -1 << '\n';
        return 0;
    }

    // Восстанавливаем путь от n до 1 (в обратном порядке)
    vector<int> path;
    for (int v = n; v != -1; v = parent[v]) {
        path.push_back(v);
        if (v == 1) break;
    }

    // Так как мы шли от n к 1, переворачиваем путь
    reverse(path.begin(), path.end());

    // Выводим путь
    for (int i = 0; i < (int)path.size(); i++) {
        cout << path[i];
        if (i + 1 < (int)path.size()) cout << " ";
    }
    cout << '\n';

    return 0;
}